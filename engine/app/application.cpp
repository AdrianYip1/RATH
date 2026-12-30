#include <engine/core/defines.hpp>
#include <engine/core/stdIncludes.hpp>

#include "application.hpp"
#include "../platform/window.hpp"
#include "../rhi_vulkan/vkDevice.hpp"
#include "../rhi_vulkan/vkSwapchain.hpp"
#include "../rhi_vulkan/vkPipeline.hpp"
#include "../rhi_vulkan/vkRender.hpp"
#include "../rhi_vulkan/vkBuffer.hpp"
#include "../rhi_vulkan/vkVertex.hpp"
#include "../rhi_vulkan/vkDescriptor.hpp"

// HELPER CONVERSION FUNCTIONS
static VkExtent2D toExtent(const RATH::Window& window) {
	auto size = window.getFramebufferSize();
	return { size.width, size.height };
}

static const std::vector<RATH::Vertex> vertices = {
	{{-0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}},
	{{0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}},
	{{0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}},
	{{-0.5f, 0.5f}, {1.0f, 1.0f, 1.0f}}
};

static const std::vector<RATH::u16> indices = {
	0, 1, 2, 2, 3, 0
};

RATH::Application::Application(const ApplicationConfig& config) :
	window(std::make_unique<Window>(config.width, config.height, config.title)),
	device(std::make_unique<Device>(window->getWindow())),
	swapchain(std::make_unique<Swapchain>(*device, toExtent(*window)))
{
	// descriptor ctor before the pipeline + declare uniform buffers/etc
	UniformData initial = { .transform = enginemath::Mat4::identity() };

	std::vector<VkBuffer> uniformHandles;
	for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		uniformBuffers.push_back(std::make_unique<Buffer>(*device, sizeof(UniformData),
			VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
			VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT));
		uniformBuffers.back()->upload(&initial, sizeof(initial));
		uniformHandles.push_back(uniformBuffers.back()->getBuffer());
	};

	std::vector<descriptorConfig> descriptorConfigs = {
			   uniformConfig{
					   .binding = 0,
					   .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
					   .buffers = uniformHandles
			   }
	};

	descriptor = std::make_unique<Descriptor>(*device, descriptorConfigs);
	pipeline = std::make_unique<Pipeline>(*device, GraphicsPipelineConfig{
				.vertexShaderFilePath = RATH_SHADER_DIR "/basic.vert.spv",
				.fragmentShaderFilePath = RATH_SHADER_DIR "/basic.frag.spv",
				.colorFormat = swapchain->getFormat(),
				.setLayouts = { descriptor->getDescriptorSetLayout() }});
	render = std::make_unique<Render>(*device, *swapchain, *pipeline);

	// handle vertex buffers
	VkDeviceSize bytes = sizeof(Vertex) * vertices.size();
	auto vertexBuffer = std::make_unique<Buffer>(*device, bytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
		VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
	vertexBuffer->upload(vertices.data(), bytes);
	vertexBuffers.push_back(std::move(vertexBuffer));

	// handle index buffer
	VkDeviceSize indexBytes = sizeof(u16) * indices.size();
	auto indexBuffer = std::make_unique<Buffer>(*device, indexBytes, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
		VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
	indexBuffer->upload(indices.data(), indexBytes);
	indexBuffers.push_back(std::move(indexBuffer));
}

RATH::Application::~Application() {

}

void RATH::Application::run() {
	onInit();
	while (!window->shouldClose()) {
		window->pollEvents();
		onUpdate(0.0f);

		// Check for framebuffer recreation
		bool outOfDate = render->drawFrame(vertexBuffers, indexBuffers);
		if (outOfDate || window->getFramebufferResized()) {
			window->setFramebufferResized(false);

			auto size = window->getFramebufferSize();
			while (size.width == 0 || size.height == 0) {
				window->waitEvents();
				size = window->getFramebufferSize();
			}
			swapchain->recreate({size.width, size.height});
			render->onSwapchainRecreated(*swapchain);
		}
	}
	vkDeviceWaitIdle(device->getDevice());
	onShutdown();
}
