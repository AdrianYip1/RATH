#include "vkDescriptor.hpp"

RATH::Descriptor::Descriptor(Device& device) :
	_device(device), descriptorSetLayout(createDescriptorSetLayout(_device))
{

}

RATH::Descriptor::~Descriptor() {
	vkDestroyDescriptorPool(_device.getDevice(), descriptorPool, nullptr);
	vkDestroyDescriptorSetLayout(_device.getDevice(), descriptorSetLayout, nullptr);
}

VkDescriptorSetLayout RATH::Descriptor::createDescriptorSetLayout(Device& _device) {
	VkDescriptorSetLayoutBinding layoutBinding = {
		.binding = 0,
		.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, // probably take in params for this in ctor
		.descriptorCount = 1,
		.stageFlags = VK_SHADER_STAGE_VERTEX_BIT // from config
	};

	VkDescriptorSetLayoutCreateInfo layoutInfo = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
		.bindingCount = 1,
		.pBindings = &layoutBinding
	};

	VkDescriptorSetLayout layout = VK_NULL_HANDLE;

	VK_CHECK(vkCreateDescriptorSetLayout(_device.getDevice(), &layoutInfo, VK_NULL_HANDLE, &layout));

	return layout;
}

VkDescriptorPool RATH::Descriptor::createDescriptorPool(Device& _device) {
	VkDescriptorPoolSize poolSize = {
		.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, // take in params in ctor again
		.descriptorCount = static_cast<u32>(MAX_FRAMES_IN_FLIGHT)
	};

	VkDescriptorPoolCreateInfo poolInfo = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
		.maxSets = static_cast<u32>(MAX_FRAMES_IN_FLIGHT),
		.poolSizeCount = 1,
		.pPoolSizes = &poolSize
	};

	VkDescriptorPool pool = VK_NULL_HANDLE;

	VK_CHECK(vkCreateDescriptorPool(_device.getDevice(), &poolInfo, VK_NULL_HANDLE, &pool));

	return pool;
}

std::vector<VkDescriptorSet> RATH::Descriptor::createDescriptorSet(Device& _device, 
																   VkDescriptorSetLayout descriptorSetLayout, 
																   VkDescriptorPool descriptorPool,
																   std::vector<VkBuffer> buffers) {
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
		VkDescriptorBufferInfo bufferInfo = {
			.buffer = buffers[i],
			.offset = 0,
			.range = sizeof(u32) // PLACEHOLDER FOR NOW
		};

		VkWriteDescriptorSet descriptorWrite = {
			.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
			.dstSet = sets[i],
			.dstBinding = 0,
			.dstArrayElement = 0,
			.descriptorCount = 1,
			.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, // PLACEHOLDER

			.pImageInfo = nullptr,
			.pBufferInfo = &bufferInfo,
			.pTexelBufferView = nullptr
		};

		vkUpdateDescriptorSets(_device.getDevice(), 1, &descriptorWrite, 0, nullptr);
	}

	return sets;
}