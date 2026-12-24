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
		Descriptor(Device& device, const descriptorConfig& config);
		~Descriptor();
		Descriptor(const Descriptor& other) = delete;
		Descriptor& operator=(const Descriptor& other) = delete;

	private:
		Device& _device;
		VkDescriptorSetLayout descriptorSetLayout = VK_NULL_HANDLE;
		VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
		std::vector<VkDescriptorSet> descriptorSets;

		static VkDescriptorSetLayout createDescriptorSetLayout(Device& _device, const descriptorConfig& config);
		static VkDescriptorPool createDescriptorPool(Device& _device, const descriptorConfig& config);
		static std::vector<VkDescriptorSet> createDescriptorSets(Device& _device, 
																VkDescriptorSetLayout descriptorSetLayout, 
																VkDescriptorPool descriptorPool,
																const descriptorConfig& config);
	};
} // namespace RATH