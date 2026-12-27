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
		Descriptor(Device& device, const std::vector<descriptorConfig>& configs);
		~Descriptor();
		Descriptor(const Descriptor& other) = delete;
		Descriptor& operator=(const Descriptor& other) = delete;

		VkDescriptorSetLayout getDescriptorSetLayout() { return descriptorSetLayout; };
		std::vector<VkDescriptorSet> getDescriptorSets() { return descriptorSets; };

	private:
		Device& _device;
		VkDescriptorSetLayout descriptorSetLayout = VK_NULL_HANDLE;
		VkDescriptorPool descriptorPool = VK_NULL_HANDLE;
		std::vector<VkDescriptorSet> descriptorSets;

		static VkDescriptorSetLayout createDescriptorSetLayout(Device& _device, const std::vector<descriptorConfig>& configs);
		static VkDescriptorPool createDescriptorPool(Device& _device, const std::vector<descriptorConfig>& configs);
		static std::vector<VkDescriptorSet> createDescriptorSets(Device& _device, 
																VkDescriptorSetLayout descriptorSetLayout, 
																VkDescriptorPool descriptorPool,
																const std::vector<descriptorConfig>& configs);
	};
} // namespace RATH