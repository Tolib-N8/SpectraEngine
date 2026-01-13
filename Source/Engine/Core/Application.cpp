#include "Application.h"
#include "Log.h"

namespace Spectra {

    Application::Application() {
        Log::Init();
        Log::Info("Spectra Engine Starting...");

        m_Window = std::make_unique<Window>(WindowProps("Spectra Engine", 1280, 720));
        
        m_GraphicsContext = std::make_unique<GraphicsContext>(m_Window.get());
        m_GraphicsContext->Init();

        m_SwapChain = std::make_unique<SwapChain>(m_GraphicsContext.get(), m_Window.get());
        m_SwapChain->Init();

        m_GraphicsPipeline = std::make_unique<GraphicsPipeline>(m_GraphicsContext.get(), m_SwapChain.get());
        // Assuming we run from the bin directory or setup CWD correctly.
        // Let's try "Shaders/" since binary is in bin/ and shaders in bin/Shaders/
        m_GraphicsPipeline->Init("Shaders/triangle.vert.spv", "Shaders/triangle.frag.spv");

        m_SwapChain->CreateFramebuffers(m_GraphicsPipeline->GetRenderPass());

        m_Renderer = std::make_unique<Renderer>(m_GraphicsContext.get(), m_SwapChain.get(), m_GraphicsPipeline.get());
        m_Renderer->Init();
        
        m_ImGuiLayer = std::make_unique<ImGuiLayer>(m_Window.get(), m_GraphicsContext.get(), m_Renderer.get());
        m_ImGuiLayer->Init();
        
        m_RenderSystem = std::make_unique<RenderSystem>();
    }

    Application::~Application() {
        if (m_GraphicsContext) {
             vkDeviceWaitIdle(m_GraphicsContext->GetDevice());
        }
        Log::Info("Spectra Engine Shutting Down...");
    }

    void Application::Run() {
        while (m_Running) {
            if (m_Window->ShouldClose()) {
                m_Running = false;
            }

            if (m_Renderer) {
                // Determine DT (simple placeholder for now)
                float dt = 0.016f; 
                OnUserUpdate(dt);
            
                // UI Frame
                m_ImGuiLayer->NewFrame();
                OnUIRender();
                
                // Render
                m_RenderSystem->Update(dt, m_Registry, *m_Renderer, m_ImGuiLayer.get());
            }

            m_Window->OnUpdate();
        }
        
        if (m_GraphicsContext) {
             vkDeviceWaitIdle(m_GraphicsContext->GetDevice());
        }
    }

    bool Application::IsKeyPressed(int key) {
        return m_Window->IsKeyPressed(key);
    }

}
