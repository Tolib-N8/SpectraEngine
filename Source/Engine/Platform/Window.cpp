#include "Window.h"
#include "../Core/Log.h"

// GLFW
#include <GLFW/glfw3.h>

namespace Spectra {

    static bool s_GLFWInitialized = false;

    static void GLFWErrorCallback(int error, const char* description) {
        // We need formatted logging later, for now simple error
        std::string msg = "GLFW Error (" + std::to_string(error) + "): " + description;
        Log::Error(msg);
    }

    Window::Window(const WindowProps& props) {
        Init(props);
    }

    Window::~Window() {
        Shutdown();
    }

    void Window::Init(const WindowProps& props) {
        m_Data.Title = props.Title;
        m_Data.Width = props.Width;
        m_Data.Height = props.Height;

        Log::Info("Creating Window: " + props.Title + " (" + std::to_string(props.Width) + "x" + std::to_string(props.Height) + ")");

        if (!s_GLFWInitialized) {
            int success = glfwInit();
            if (!success) {
                Log::Error("Could not initialize GLFW!");
                return;
            }
            glfwSetErrorCallback(GLFWErrorCallback);
            s_GLFWInitialized = true;
        }

        // Vulkan support (no OpenGL context)
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE); // MVP: No resizing yet

        m_Window = glfwCreateWindow((int)props.Width, (int)props.Height, m_Data.Title.c_str(), nullptr, nullptr);
        if (!m_Window) {
            Log::Error("Failed to create GLFW Window!");
            return;
        }

        // Store pointer to this specific window instance if we need events later
        glfwSetWindowUserPointer(m_Window, &m_Data);
        
        Log::Info("Window Initialized Successfully.");
    }

    void Window::Shutdown() {
        if (m_Window) {
            glfwDestroyWindow(m_Window);
        }
        
        // Note: glfwTerminate should probably be called by Application, but for single window app this is ok to do at end
        // For multi-window, we need a ref counter. 
    }

    void Window::OnUpdate() {
        if (m_Window) {
            glfwPollEvents();
            glfwSwapBuffers(m_Window);
        }
    }

    bool Window::IsKeyPressed(int keyCode) {
        if (!m_Window) return false;
        auto state = glfwGetKey(m_Window, keyCode);
        return state == GLFW_PRESS || state == GLFW_REPEAT;
    }

    bool Window::ShouldClose() const {
        return m_Window && glfwWindowShouldClose(m_Window);
    }

}
