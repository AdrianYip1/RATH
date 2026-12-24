#pragma once

#include <vulkan/vulkan.h>
#include <engine/core/defines.hpp>
#include <engine/core/stdIncludes.hpp>

#include "vkDevice.hpp"

#include "RATH_VULKAN_RHI_MACROS.hpp"

#include "vkCommon.hpp"

namespace RATH {
	class Descriptor {
	public:
		Descriptor(Device& device);
		~Descriptor();
		Descriptor(const Descriptor& other) = delete;
		Descriptor& operator=(const Descriptor& other) = delete;

	private:
		Device& _device;
		VkDescriptorSetLayout descriptorSetLayout = VK_NULL_HANDLE;
		VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
		std::vector<VkDescriptorSet> descriptorSet;
		std::vector<VkBuffer> buffers;

		static VkDescriptorSetLayout createDescriptorSetLayout(Device& _device);
		static VkDescriptorPool createDescriptorPool(Device& _device);
		static std::vector<VkDescriptorSet> createDescriptorSet(Device& _device, 
																VkDescriptorSetLayout descriptorSetLayout, 
																VkDescriptorPool descriptorPool,
																std::vector<VkBuffer> buffers);
	};
} // namespace RATH