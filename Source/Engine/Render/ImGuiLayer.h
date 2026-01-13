#pragma once

#include "GraphicsContext.h"
#include "Renderer.h"
#include "../Platform/Window.h"
#include <imgui.h>

namespace Spectra {

    class ImGuiLayer {
    public:
        ImGuiLayer(Window* window, GraphicsContext* context, Renderer* renderer);
        ~ImGuiLayer();

        void Init();
        void NewFrame();
        void Render(VkCommandBuffer commandBuffer);
        void Shutdown();

    private:
        void CreateDescriptorPool();

    private:
        Window* m_Window;
        GraphicsContext* m_Context;
        Renderer* m_Renderer;
        VkDescriptorPool m_DescriptorPool = VK_NULL_HANDLE;
    };

}
