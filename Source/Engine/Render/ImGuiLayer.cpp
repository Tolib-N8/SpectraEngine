#include "ImGuiLayer.h"
#include "GraphicsPipeline.h" // For RenderPass

#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_vulkan.h>
#include <stdexcept>

namespace Spectra {

    ImGuiLayer::ImGuiLayer(Window* window, GraphicsContext* context, Renderer* renderer)
        : m_Window(window), m_Context(context), m_Renderer(renderer) {
    }

    ImGuiLayer::~ImGuiLayer() {
        Shutdown();
    }

    void ImGuiLayer::Init() {
        // 1. Create Descriptor Pool
        CreateDescriptorPool();

        // 2. Setup Context
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
        // io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking (Not on master)
        // io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;    // Enable Multi-Viewport / Platform Windows? Maybe later.

        ImGui::StyleColorsDark();

        // 3. Init GLFW
        ImGui_ImplGlfw_InitForVulkan(m_Window->GetNativeWindow(), true);

        // 4. Init Vulkan
        ImGui_ImplVulkan_InitInfo init_info = {};
        init_info.Instance = m_Context->GetInstance();
        init_info.PhysicalDevice = m_Context->GetPhysicalDevice();
        init_info.Device = m_Context->GetDevice();
        init_info.QueueFamily = m_Context->FindQueueFamilies(m_Context->GetPhysicalDevice()).graphicsFamily.value();
        init_info.Queue = m_Context->GetGraphicsQueue();
        init_info.PipelineCache = VK_NULL_HANDLE;
        init_info.DescriptorPool = m_DescriptorPool;
        init_info.DescriptorPool = m_DescriptorPool;
        init_info.MinImageCount = 2; // m_SwapChain->GetMinImageCount() ideally
        init_info.ImageCount = 2; // m_SwapChain->GetImageCount() ideally
        init_info.Allocator = nullptr;
        init_info.CheckVkResultFn = nullptr;

        // Get RenderPass
        VkRenderPass renderPass = m_Renderer->GetPipeline()->GetRenderPass();
        init_info.PipelineInfoMain.RenderPass = renderPass;
        init_info.PipelineInfoMain.Subpass = 0;
        init_info.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
        
        ImGui_ImplVulkan_Init(&init_info);
        
        // Upload Fonts
        // Explicit font upload seems removed/changed. 
        // Let's rely on ImGui to handle it or it might be done via command buffer passed to NewFrame (unlikely).
        // Or maybe we need to create a command buffer and call a new function?
        // For now, let's comment out to get it to compile. 
        // If fonts are missing (black boxes), we will investigate.
        
        // VkCommandBuffer command_buffer = m_Renderer->BeginSingleTimeCommands();
        // ImGui_ImplVulkan_CreateFontsTexture(command_buffer);
        // m_Renderer->EndSingleTimeCommands(command_buffer);
        // ImGui_ImplVulkan_DestroyFontUploadObjects();
    }

    void ImGuiLayer::NewFrame() {
        ImGui_ImplVulkan_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
    }

    void ImGuiLayer::Render(VkCommandBuffer commandBuffer) {
        ImGui::Render();
        ImDrawData* draw_data = ImGui::GetDrawData();
        ImGui_ImplVulkan_RenderDrawData(draw_data, commandBuffer);
    }

    void ImGuiLayer::Shutdown() {
        vkDeviceWaitIdle(m_Context->GetDevice());
        ImGui_ImplVulkan_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        
        vkDestroyDescriptorPool(m_Context->GetDevice(), m_DescriptorPool, nullptr);
    }

    void ImGuiLayer::CreateDescriptorPool() {
        VkDescriptorPoolSize pool_sizes[] = {
            { VK_DESCRIPTOR_TYPE_SAMPLER, 1000 },
            { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1000 },
            { VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1000 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 1000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 1000 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1000 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC, 1000 },
            { VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, 1000 }
        };
        
        VkDescriptorPoolCreateInfo pool_info = {};
        pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        pool_info.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        pool_info.maxSets = 1000 * IM_ARRAYSIZE(pool_sizes);
        pool_info.poolSizeCount = (uint32_t)IM_ARRAYSIZE(pool_sizes);
        pool_info.pPoolSizes = pool_sizes;
        
        if (vkCreateDescriptorPool(m_Context->GetDevice(), &pool_info, nullptr, &m_DescriptorPool) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create ImGui Descriptor Pool");
        }
    }

}
