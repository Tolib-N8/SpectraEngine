#pragma once

#include <string>
#include <cstdint>

struct GLFWwindow;

namespace Spectra {

    struct WindowProps {
        std::string Title;
        uint32_t Width;
        uint32_t Height;

        WindowProps(const std::string& title = "Spectra Engine",
                    uint32_t width = 1280,
                    uint32_t height = 720)
            : Title(title), Width(width), Height(height) {}
    };

    class Window {
    public:
        Window(const WindowProps& props);
        ~Window();

        void OnUpdate();

        [[nodiscard]] bool ShouldClose() const;
        
        bool IsKeyPressed(int keyCode);

        [[nodiscard]] uint32_t GetWidth() const { return m_Data.Width; }
        [[nodiscard]] uint32_t GetHeight() const { return m_Data.Height; }
        [[nodiscard]] GLFWwindow* GetNativeWindow() const { return m_Window; }

    private:
        void Init(const WindowProps& props);
        void Shutdown();

    private:
        GLFWwindow* m_Window;

        struct WindowData {
            std::string Title;
            uint32_t Width;
            uint32_t Height;
        };

        WindowData m_Data;
    };

}
