#pragma once

#include <vulkan/vulkan.h>
#include <engine/core/defines.hpp>
#include <engine/core/stdIncludes.hpp>

#include "vkDevice.hpp"

#include "RATH_VULKAN_RHI_MACROS.hpp"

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

		static VkDescriptorSetLayout createDescriptorSetLayout(Device& _device);
	};
} // namespace RATH