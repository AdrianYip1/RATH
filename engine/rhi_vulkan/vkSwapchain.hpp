#pragma once

#include <vulkan/vulkan.h>
#include <engine/core/defines.hpp>
#include <engine/core/stdIncludes.hpp>

#include "vkDevice.hpp"

#include "RATH_VULKAN_RHI_MACROS.hpp"

namespace RATH {

	class Swapchain {
	public:
		Swapchain(Device& device, VkExtent2D desiredExtent);
		~Swapchain();
		Swapchain(const Swapchain& other) = delete;
		Swapchain& operator=(const Swapchain& other) = delete;

		VkSwapchainKHR getSwapchain() { return swapchain; };
		VkFormat getFormat() { return _format; };
		VkExtent2D getExtent() { return _extent; };

		std::vector<VkImage>& getImages() { return images; };
		std::vector<VkImageView>& getImageViews() { return imageViews; };

		void recreate(VkExtent2D desiredExtent);

	private:
		Device& _device;

		SwapchainSupportDetails swapchainSupport;
		VkFormat _format;
		VkExtent2D _extent;
		VkSwapchainKHR swapchain = VK_NULL_HANDLE;
		std::vector<VkImage> images;
		std::vector<VkImageView> imageViews;

		static VkSwapchainKHR createSwapchain(VkExtent2D desiredExtent, Device& device, SwapchainSupportDetails swapchainSupport,
											  VkFormat& _format, VkExtent2D& _extent, VkSwapchainKHR oldSwapchain = VK_NULL_HANDLE);

		static std::vector<VkImage> getSwapchainImages(Device& device, VkSwapchainKHR swapchain);

		static std::vector<VkImageView> getImageViews(Device& device, std::vector<VkImage>& images, VkFormat _format);
	};
} // namespace RATH