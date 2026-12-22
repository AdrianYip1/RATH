#include "vkDescriptor.hpp"

RATH::Descriptor::Descriptor(Device& device) :
	_device(device), descriptorSetLayout(createDescriptorSetLayout(_device))
{

}

RATH::Descriptor::~Descriptor() {
	vkDestroyDescriptorSetLayout(_device.getDevice(), descriptorSetLayout, nullptr);
}

VkDescriptorSetLayout RATH::Descriptor::createDescriptorSetLayout(Device& _device) {
	VkDescriptorSetLayoutBinding uboLayoutBinding = {
		.binding = 0,
		.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, // probably take in params for this in ctor
		.descriptorCount = 1,
		.stageFlags = VK_SHADER_STAGE_VERTEX_BIT
	};

	VkDescriptorSetLayoutCreateInfo layoutInfo = {
		.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
		.bindingCount = 1,
		.pBindings = &uboLayoutBinding
	};

	VkDescriptorSetLayout layout = VK_NULL_HANDLE;

	VK_CHECK(vkCreateDescriptorSetLayout(_device.getDevice(), &layoutInfo, VK_NULL_HANDLE, &layout));

	return layout;
}