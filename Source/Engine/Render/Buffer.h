#pragma once

#include "GraphicsContext.h"
#include <vulkan/vulkan.h>

namespace Spectra {

    class Buffer {
    public:
        Buffer(GraphicsContext* context, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties);
        ~Buffer();

        VkResult Map(VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0);
        void Unmap();
        
        void WriteToBuffer(void* data, VkDeviceSize size = VK_WHOLE_SIZE, VkDeviceSize offset = 0);
        
        VkBuffer GetBuffer() const { return m_Buffer; }
        VkDeviceMemory GetMemory() const { return m_BufferMemory; }

    private:
        GraphicsContext* m_Context;
        VkDeviceSize m_Size;
        VkBuffer m_Buffer = VK_NULL_HANDLE;
        VkDeviceMemory m_BufferMemory = VK_NULL_HANDLE;
        void* m_Mapped = nullptr;
    };

}
