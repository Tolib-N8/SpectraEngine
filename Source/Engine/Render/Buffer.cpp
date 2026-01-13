#include "Buffer.h"
#include <stdexcept>
#include <cstring>

namespace Spectra {

    Buffer::Buffer(GraphicsContext* context, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties)
        : m_Context(context), m_Size(size) {
        
        VkDevice device = m_Context->GetDevice();

        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = size;
        bufferInfo.usage = usage;
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        if (vkCreateBuffer(device, &bufferInfo, nullptr, &m_Buffer) != VK_SUCCESS) {
            throw std::runtime_error("failed to create buffer!");
        }

        VkMemoryRequirements memRequirements;
        vkGetBufferMemoryRequirements(device, m_Buffer, &memRequirements);

        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memRequirements.size;
        allocInfo.memoryTypeIndex = m_Context->FindMemoryType(memRequirements.memoryTypeBits, properties);

        if (vkAllocateMemory(device, &allocInfo, nullptr, &m_BufferMemory) != VK_SUCCESS) {
            throw std::runtime_error("failed to allocate buffer memory!");
        }

        vkBindBufferMemory(device, m_Buffer, m_BufferMemory, 0);
    }

    Buffer::~Buffer() {
        if (m_Buffer) {
            vkDestroyBuffer(m_Context->GetDevice(), m_Buffer, nullptr);
        }
        if (m_BufferMemory) {
            vkFreeMemory(m_Context->GetDevice(), m_BufferMemory, nullptr);
        }
    }

    VkResult Buffer::Map(VkDeviceSize size, VkDeviceSize offset) {
        return vkMapMemory(m_Context->GetDevice(), m_BufferMemory, offset, size, 0, &m_Mapped);
    }

    void Buffer::Unmap() {
        if (m_Mapped) {
            vkUnmapMemory(m_Context->GetDevice(), m_BufferMemory);
            m_Mapped = nullptr;
        }
    }

    void Buffer::WriteToBuffer(void* data, VkDeviceSize size, VkDeviceSize offset) {
        if (size == VK_WHOLE_SIZE) {
            memcpy(m_Mapped, data, m_Size);
        } else {
            char* memOffset = (char*)m_Mapped;
            memOffset += offset;
            memcpy(memOffset, data, size);
        }
    }

}
