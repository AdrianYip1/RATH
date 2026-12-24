// Common structs that will be used throughout (like config)
#pragma once

#include <vulkan/vulkan.h>
#include <engine/core/defines.hpp>
#include <engine/core/stdIncludes.hpp>

#include "RATH_VULKAN_RHI_MACROS.hpp"

namespace RATH {
	struct uniformConfig {
		u32 binding = -1;
		u32 descriptorCount = 1; 
		VkShaderStageFlags stageFlags; // vertex only, fragment only, both
	};

	struct textureConfig {

	};

} // namespace RATH