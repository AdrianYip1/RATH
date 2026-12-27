// Common structs that will be used throughout (like config)
#pragma once

#include <vulkan/vulkan.h>
#include <engine/core/defines.hpp>
#include <engine/core/stdIncludes.hpp>

#include "RATH_VULKAN_RHI_MACROS.hpp"

namespace RATH {
	// descriptor configs start
	struct uniformConfig {
		static constexpr VkDescriptorType descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
		u32 binding = 0;
		u32 descriptorCount = 1; 
		VkShaderStageFlags stageFlags = 0; // vertex only, fragment only, both
		std::vector<VkBuffer> buffers;
		VkDeviceSize range = VK_WHOLE_SIZE;
	};

	struct textureConfig {
		static constexpr VkDescriptorType descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		u32 binding = 0;
		u32 descriptorCount = 1;
		VkShaderStageFlags stageFlags = 0;
		VkImageView imageView = VK_NULL_HANDLE;
		VkSampler sampler = VK_NULL_HANDLE;	
	};

	using descriptorConfig = std::variant<uniformConfig, textureConfig>;
	// descriptor configs end

} // namespace RATH