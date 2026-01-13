# Engine Library
add_library(SpectraEngine SHARED
    Core/Log.cpp
    Core/Log.h
    Core/Application.h
    Core/Application.cpp
    ECS/Entity.h
    ECS/Component.h
    ECS/Registry.h
    ECS/Registry.cpp
    ECS/SparseSet.h
    ECS/SystemManager.h
    ECS/SystemManager.cpp
    ECS/SystemManager.cpp
    ECS/View.h
    ECS/Components/TransformComponent.h
    ECS/Components/MeshComponent.h
    ECS/Components/CameraComponent.h
    ECS/Components/LightComponent.h
    ECS/Systems/RenderSystem.h
    ECS/Systems/RenderSystem.cpp
    Platform/Window.h
    Platform/Window.cpp
    Render/GraphicsContext.h
    Render/GraphicsContext.cpp
    Render/SwapChain.h
    Render/SwapChain.cpp
    Render/Shader.h
    Render/Shader.cpp
    Render/GraphicsPipeline.h
    Render/GraphicsPipeline.cpp
    Render/Renderer.h
    Render/Renderer.cpp
    Render/Buffer.h
    Render/Buffer.cpp
    Render/Texture.cpp
    Render/Texture.h
    Render/Camera.cpp
    Render/Camera.h
    Render/ImGuiLayer.h
    Render/ImGuiLayer.cpp
)

# Fetch GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG master
)
FetchContent_MakeAvailable(glm)

FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
)
FetchContent_Declare(
    tinyobjloader
    GIT_REPOSITORY https://github.com/tinyobjloader/tinyobjloader.git
    GIT_TAG release
)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG master
)
FetchContent_MakeAvailable(tinyobjloader imgui)

FetchContent_GetProperties(stb)
FetchContent_GetProperties(tinyobjloader)
FetchContent_GetProperties(imgui)

target_include_directories(SpectraEngine PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${glm_SOURCE_DIR}
    ${CMAKE_BINARY_DIR}/_deps/stb-src
    ${tinyobjloader_SOURCE_DIR}
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

# Add ImGui Sources
target_sources(SpectraEngine PRIVATE
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_vulkan.cpp
)

# Link Dependencies
# find_package(Vulkan REQUIRED) -> Failed on system, manual fallback:
find_library(VULKAN_LIB vulkan REQUIRED)
target_link_libraries(SpectraEngine PUBLIC glfw Vulkan::Headers ${VULKAN_LIB} tinyobjloader)

# Standard C++20
target_compile_features(SpectraEngine PUBLIC cxx_std_20)

# Defines
target_compile_definitions(SpectraEngine PRIVATE SPECTRA_BUILD_DLL)
target_compile_definitions(SpectraEngine PUBLIC SPECTRA_PLATFORM_LINUX) 
