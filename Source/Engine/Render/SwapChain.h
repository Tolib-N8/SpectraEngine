#pragma once

#include "GraphicsContext.h"
#include <vector>

namespace Spectra {

    class Window;

    class SwapChain {
    public:
        SwapChain(GraphicsContext* context, Window* window);
        ~SwapChain();

        void Init();
        void CreateFramebuffers(VkRenderPass renderPass);

        VkSwapchainKHR GetHandle() const { return m_SwapChain; }
        VkFormat GetImageFormat() const { return m_SwapChainImageFormat; }
        VkExtent2D GetExtent() const { return m_SwapChainExtent; }
        const std::vector<VkImageView>& GetImageViews() const { return m_SwapChainImageViews; }
        const std::vector<VkFramebuffer>& GetFramebuffers() const { return m_Framebuffers; }

    private:
        VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
        VkPresentModeKHR ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
        VkExtent2D ChooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities);
        void CreateImageViews();

    private:
        GraphicsContext* m_Context;
        Window* m_Window;

        VkSwapchainKHR m_SwapChain = VK_NULL_HANDLE;
        std::vector<VkImage> m_SwapChainImages;
        VkFormat m_SwapChainImageFormat;
        VkExtent2D m_SwapChainExtent;
        std::vector<VkImageView> m_SwapChainImageViews;
        std::vector<VkFramebuffer> m_Framebuffers;

        VkImage m_DepthImage = VK_NULL_HANDLE;
        VkDeviceMemory m_DepthImageMemory = VK_NULL_HANDLE;
        VkImageView m_DepthImageView = VK_NULL_HANDLE;

        void CreateDepthResources();
        VkFormat FindDepthFormat();
    };

}
