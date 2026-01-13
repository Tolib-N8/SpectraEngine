#pragma once

#include "GraphicsPipeline.h"
#include "SwapChain.h"
#include "Texture.h"
#include "Buffer.h"
#include <vulkan/vulkan.h>
#include <vector>
#include <memory>
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

namespace Spectra {
    class ImGuiLayer;

    struct Mesh {
        std::unique_ptr<Buffer> VertexBuffer;
        std::unique_ptr<Buffer> IndexBuffer;
        uint32_t IndexCount;
    };

    struct UniformBufferObject {
        alignas(16) glm::mat4 view;
        alignas(16) glm::mat4 proj;
    };

    struct PushConstantData {
        glm::mat4 model;
        alignas(16) glm::vec3 lightPos;
        alignas(16) glm::vec3 viewPos;
        alignas(16) glm::vec3 lightColor;
    };

    class Renderer {
    public:
        Renderer(GraphicsContext* context, SwapChain* swapChain, GraphicsPipeline* pipeline);
        ~Renderer();

        void Init();
        void WaitForIdle();
        
        // New Frame Control
        bool BeginFrame(const glm::mat4& view, const glm::mat4& proj);
        void EndFrame();
        void DrawEntity(const std::string& modelPath, const std::string& texturePath, const PushConstantData& pushData);
        void DrawGUI(ImGuiLayer* uiLayer);

        // Resource Management
        void LoadModel(const std::string& path);
        
        GraphicsPipeline* GetPipeline() const { return m_Pipeline; }

        // Public Helpers (used by Texture, etc.)
        VkCommandBuffer BeginSingleTimeCommands();
        void EndSingleTimeCommands(VkCommandBuffer commandBuffer);
        void CopyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);

    private:
        void CreateCommandPool();
        void CreateCommandBuffers();
        void CreateSyncObjects();
        
        void CreateUniformBuffers();
        void CreateDescriptorPool();
        void CreateDescriptorSets();
        
        void UpdateUniformBuffer(uint32_t currentImage, const glm::mat4& view, const glm::mat4& proj);

        // Internal Helpers
        void CreateVertexBuffer(const std::vector<Vertex>& vertices, Mesh& mesh);
        void CreateIndexBuffer(const std::vector<uint16_t>& indices, Mesh& mesh);

    private:
        GraphicsContext* m_Context;
        SwapChain* m_SwapChain;
        GraphicsPipeline* m_Pipeline;

        VkCommandPool m_CommandPool = VK_NULL_HANDLE;
        std::vector<VkCommandBuffer> m_CommandBuffers;

        // Sync Objects
        std::vector<VkSemaphore> m_ImageAvailableSemaphores;
        std::vector<VkSemaphore> m_RenderFinishedSemaphores;
        std::vector<VkFence> m_InFlightFences;

        // Mesh Cache
        std::unordered_map<std::string, Mesh> m_Meshes;
        
        // Default Checkerboard Texture (fallback)
        std::unique_ptr<Texture> m_Texture;

        std::vector<std::unique_ptr<Buffer>> m_UniformBuffers;

        VkDescriptorPool m_DescriptorPool = VK_NULL_HANDLE;
        std::vector<VkDescriptorSet> m_DescriptorSets;

        uint32_t m_CurrentFrame = 0;
        uint32_t m_ImageIndex = 0;
        
        static const int MAX_FRAMES_IN_FLIGHT = 2;
    };

}
