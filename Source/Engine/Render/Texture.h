#pragma once

#include "GraphicsContext.h"
#include <vulkan/vulkan.h>
#include <string>

namespace Spectra {

    class Renderer; // Forward declaration

    class Texture {
    public:
        Texture(GraphicsContext* context, Renderer* renderer, const std::string& path);
        ~Texture();

        VkImageView GetImageView() const { return m_TextureImageView; }
        VkSampler GetSampler() const { return m_TextureSampler; }

    private:
        void CreateTextureImage(const std::string& path);
        void CreateTextureImageView();
        void CreateTextureSampler();

        void TransitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout);
        void CopyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height);

        GraphicsContext* m_Context;
        Renderer* m_Renderer;

        VkImage m_TextureImage = VK_NULL_HANDLE;
        VkDeviceMemory m_TextureImageMemory = VK_NULL_HANDLE;
        VkImageView m_TextureImageView = VK_NULL_HANDLE;
        VkSampler m_TextureSampler = VK_NULL_HANDLE;

        uint32_t m_Width;
        uint32_t m_Height;
    };

}
