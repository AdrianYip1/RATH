#include "vkDescriptor.hpp"

RATH::Descriptor::Descriptor(Device& device, const std::vector<descriptorConfig>& configs) :
	_device(device), descriptorSetLayout(createDescriptorSetLayout(_device, configs)),
	descriptorPool(createDescriptorPool(_device, configs)),
	descriptorSets(createDescriptorSets(_device, descriptorSetLayout, descriptorPool, configs))
{

}

RATH::Descriptor::~Descriptor() {
	vkDestroyDescriptorPool(_device.getDevice(), descriptorPool, nullptr);
	vkDestroyDescriptorSetLayout(_device.getDevice(), descriptorSetLayout, nullptr);
}

VkDescriptorSetLayout RATH::Descriptor::createDescriptorSetLayout(Device& _device, const std::vector<descriptorConfig>& configs) {
	std::vector<VkDescriptorSetLayoutBinding> bindings;
	bindings.reserve(configs.size());
	
	for (const auto& config : configs) {
		VkDescriptorSetLayoutBinding layoutBinding = std::visit([](const auto& config) {
			return VkDescriptorSetLayoutBinding{
				.binding = config.binding,
				.descriptorType = config.descriptorType,
				.descriptorCount = config.descriptorCount,
				.stageFlags = config.stageFlags
			};
		}, config);
		
		bindings.push_back(layoutBinding);
	}

	
	VkDescriptorSetLayoutCreateInfo layoutInfo = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
		.bindingCount = static_cast<u32>(configs.size()),
		.pBindings = bindings.data()
	};

	VkDescriptorSetLayout layout = VK_NULL_HANDLE;

	VK_CHECK(vkCreateDescriptorSetLayout(_device.getDevice(), &layoutInfo, VK_NULL_HANDLE, &layout));

	return layout;
}

VkDescriptorPool RATH::Descriptor::createDescriptorPool(Device& _device, const std::vector<descriptorConfig>& configs) {
	std::vector<VkDescriptorPoolSize> poolSizes;
	poolSizes.reserve(configs.size());
	
	for (const auto& config : configs) {
		VkDescriptorPoolSize poolSize = std::visit([](const auto& config) {
			return VkDescriptorPoolSize{
				.type = config.descriptorType,
				.descriptorCount = config.descriptorCount * static_cast<u32>(MAX_FRAMES_IN_FLIGHT)
			};
		}, config);
		poolSizes.push_back(poolSize);
	}

	VkDescriptorPoolCreateInfo poolInfo = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
		.maxSets = static_cast<u32>(MAX_FRAMES_IN_FLIGHT),
		.poolSizeCount = static_cast<u32>(poolSizes.size()),
		.pPoolSizes = poolSizes.data()
	};

	VkDescriptorPool pool = VK_NULL_HANDLE;

	VK_CHECK(vkCreateDescriptorPool(_device.getDevice(), &poolInfo, VK_NULL_HANDLE, &pool));

	return pool;
}

std::vector<VkDescriptorSet> RATH::Descriptor::createDescriptorSets(Device& _device, 
																   VkDescriptorSetLayout descriptorSetLayout, 
																   VkDescriptorPool descriptorPool,
																   const std::vector<descriptorConfig>& configs) {
	std::vector<VkDescriptorSetLayout> layouts(MAX_FRAMES_IN_FLIGHT, descriptorSetLayout);

	VkDescriptorSetAllocateInfo allocInfo = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
		.descriptorPool = descriptorPool,
		.descriptorSetCount = static_cast<u32>(MAX_FRAMES_IN_FLIGHT),	
		.pSetLayouts = layouts.data()
	};

	std::vector<VkDescriptorSet> sets;
	sets.resize(MAX_FRAMES_IN_FLIGHT);

	VK_CHECK(vkAllocateDescriptorSets(_device.getDevice(), &allocInfo, sets.data()));

	// populate the descriptors
	for (size i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		for (const auto& config : configs) {
			VkDescriptorBufferInfo bufferInfo = {};
			VkDescriptorImageInfo imageInfo = {};

			VkWriteDescriptorSet descriptorWrite = {
				.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
				.dstSet = sets[i],
				.dstArrayElement = 0
			};

			if (std::holds_alternative<uniformConfig>(config)) {
				const uniformConfig& uniform = std::get<uniformConfig>(config);
				if (uniform.buffers.size() != MAX_FRAMES_IN_FLIGHT) {
					throw std::runtime_error("uniformConfig doesn't have one buffer per frame in flight");
				}

				bufferInfo = {
					.buffer = uniform.buffers[i],
					.offset = 0,
					.range = uniform.range
				};

				descriptorWrite.dstBinding = uniform.binding;
				descriptorWrite.descriptorType = uniform.descriptorType;
				descriptorWrite.descriptorCount = uniform.descriptorCount;
				descriptorWrite.pBufferInfo = &bufferInfo;
			}
			else if (std::holds_alternative<textureConfig>(config)) {
				const textureConfig& texture = std::get<textureConfig>(config);
				imageInfo = {
					.sampler = texture.sampler,
					.imageView = texture.imageView,
					.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
				};
				descriptorWrite.dstBinding = texture.binding;
				descriptorWrite.descriptorType = texture.descriptorType;
				descriptorWrite.descriptorCount = texture.descriptorCount;
				descriptorWrite.pImageInfo = &imageInfo;
			}

			vkUpdateDescriptorSets(_device.getDevice(), 1, &descriptorWrite, 0, nullptr);
		}
	}

	return sets;
}