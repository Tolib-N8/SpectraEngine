#pragma once

#include "Platform/Window.h"
#include "Render/GraphicsContext.h"
#include "Render/SwapChain.h"
#include "Render/GraphicsPipeline.h"
#include "Render/Renderer.h"
#include "../ECS/Registry.h"
#include "../ECS/Systems/RenderSystem.h"
#include "../Render/ImGuiLayer.h"
#include <memory>

namespace Spectra {

    class Application {
    public:
        Application();
        virtual ~Application();

        void Run();
        
        virtual void OnUserUpdate(float dt) {}
        virtual void OnUIRender() {} // Added this line
        
        Registry& GetRegistry() { return m_Registry; }
        
        bool IsKeyPressed(int key);

    private:
        std::unique_ptr<Window> m_Window;
        std::unique_ptr<GraphicsContext> m_GraphicsContext;
        std::unique_ptr<SwapChain> m_SwapChain;
        std::unique_ptr<GraphicsPipeline> m_GraphicsPipeline;
        std::unique_ptr<Renderer> m_Renderer;
        std::unique_ptr<ImGuiLayer> m_ImGuiLayer;
        
        Registry m_Registry;
        std::unique_ptr<RenderSystem> m_RenderSystem;
        
        bool m_Running = true;
    };

    // To be defined in Client (Launcher)
    Application* CreateApplication();

}
