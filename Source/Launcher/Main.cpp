#include "../Engine/Core/Application.h"
#include "../Engine/ECS/Components/TransformComponent.h"
#include "../Engine/ECS/Components/MeshComponent.h"
#include "../Engine/ECS/Components/CameraComponent.h"
#include "../Engine/ECS/Components/LightComponent.h"
#include <imgui.h>

// Define the client application
class SpectraApp : public Spectra::Application {
public:
    Spectra::Entity m_CameraEntity;
    Spectra::Entity m_LightEntity;
    Spectra::Entity m_CubeEntity;

    SpectraApp() {
        // Custom Init
    }
    
    void Init() {
        // Find Camera Entity (or store it on creation)
        // Since CreateApplication is called BEFORE Run, we can cache it?
        // Actually Main logic below creates entities. 
        // We should move Entity creation INTO Init or constructor?
        // But Application constructor creates Registry? 
        // No, Application owns Registry.
        
        // Let's creating entities in Constructor of App?
        // But CreateApplication returns new SpectraApp.
        // So we can do it in constructor.
    }

    void OnUserUpdate(float dt) override {
        // Camera Movement
        auto& reg = GetRegistry();
        Spectra::TransformComponent& t = reg.Get<Spectra::TransformComponent>(m_CameraEntity);
        float speed = 5.0f * dt;
        
        if (IsKeyPressed(87)) t.Position += reg.Get<Spectra::CameraComponent>(m_CameraEntity).CameraInstance.GetForward() * speed; // W
        if (IsKeyPressed(83)) t.Position -= reg.Get<Spectra::CameraComponent>(m_CameraEntity).CameraInstance.GetForward() * speed; // S
        if (IsKeyPressed(65)) t.Position -= reg.Get<Spectra::CameraComponent>(m_CameraEntity).CameraInstance.GetRight() * speed; // A
        if (IsKeyPressed(68)) t.Position += reg.Get<Spectra::CameraComponent>(m_CameraEntity).CameraInstance.GetRight() * speed; // D
        if (IsKeyPressed(81)) t.Position.y -= speed; // Q (Down)
        if (IsKeyPressed(69)) t.Position.y += speed; // E (Up)
        
        // Rotate Cube
        if (reg.IsAlive(m_CubeEntity)) {
            auto& tCube = reg.Get<Spectra::TransformComponent>(m_CubeEntity);
            tCube.Rotation.y += 90.0f * dt;
        }
    }
    
    void OnUIRender() override {
        ImGui::Begin("Scene Settings");
        
        ImGui::Text("Application Average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
        
        auto& reg = GetRegistry();
        if (reg.IsAlive(m_LightEntity)) {
             auto& lightT = reg.Get<Spectra::TransformComponent>(m_LightEntity);
             auto& lightC = reg.Get<Spectra::LightComponent>(m_LightEntity);
             
             ImGui::Separator();
             ImGui::Text("Light Control");
             ImGui::DragFloat3("Position", &lightT.Position.x, 0.1f);
             ImGui::ColorEdit3("Color", &lightC.Color.r);
             ImGui::DragFloat("Intensity", &lightC.Intensity, 0.1f, 0.0f, 100.0f);
        }
        
        ImGui::End();
        
        // ImGui::ShowDemoWindow();
    }
};

Spectra::Application* Spectra::CreateApplication() {
    return new SpectraApp();
}

// Entry Point
int main(int argc, char** argv) {
    auto app = (SpectraApp*)Spectra::CreateApplication(); // Cast to derived
    
    // Create Entities
    auto& registry = app->GetRegistry();
    
    // Entity 0: Camera
    auto cameraEntity = registry.CreateEntity();
    app->m_CameraEntity = cameraEntity; // Store for update loop
    Spectra::TransformComponent cameraTransform{};
    cameraTransform.Position = {0.0f, 0.0f, 5.0f}; // Back 5 units
    cameraTransform.Rotation = {0.0f, 0.0f, 0.0f};
    
    Spectra::CameraComponent cameraComp{};
    cameraComp.IsPrimary = true;
    cameraComp.CameraInstance.SetPerspective(45.0f, 1280.0f/720.0f, 0.1f, 1000.0f);
    
    registry.Emplace<Spectra::TransformComponent>(cameraEntity, cameraTransform);
    registry.Emplace<Spectra::CameraComponent>(cameraEntity, cameraComp);

    // Entity 3: Light
    auto lightEntity = registry.CreateEntity();
    app->m_LightEntity = lightEntity; // Store
    Spectra::TransformComponent lightTransform{};
    lightTransform.Position = {2.0f, 2.0f, 2.0f};
    registry.Emplace<Spectra::TransformComponent>(lightEntity, lightTransform);
    
    Spectra::LightComponent lightComp{};
    lightComp.Color = {1.0f, 1.0f, 1.0f};
    lightComp.Intensity = 1.0f;
    registry.Emplace<Spectra::LightComponent>(lightEntity, lightComp);

    // Entity 1: Rotating Cube
    auto entity = registry.CreateEntity();
    app->m_CubeEntity = entity; // Store
    
    Spectra::TransformComponent transform{};
    transform.Position = {0.0f, 0.0f, 0.0f};
    transform.Scale = {1.0f, 1.0f, 1.0f};
    // Rotation logic will need a system or update loop in Main? 
    // For now static or handled by RenderSystem? 
    // RenderSystem just renders. LogicSystem needed for rotation.
    // Or I manually rotate in Main loop?
    // Main loop is encapsulated in app->Run().
    // So I can't update it easily unless I add logic system or callback.
    // Let's add rotation to TransformComponent directly or making RenderSystem rotate it for testing (BAD).
    // Better: Add "ScriptSystem" or just accept static cube for now and verification.
    // Or I can just verify static cube first.
    
    registry.Emplace<Spectra::TransformComponent>(entity, transform);
    registry.Emplace<Spectra::MeshComponent>(entity, "models/sample_model.obj", "checkerboard");

    // Entity 2: Another Cube offset
    auto entity2 = registry.CreateEntity();
    Spectra::TransformComponent transform2{};
    transform2.Position = {1.5f, 0.0f, 0.0f};
    
    registry.Emplace<Spectra::TransformComponent>(entity2, transform2);
    registry.Emplace<Spectra::MeshComponent>(entity2, "models/sample_model.obj", "checkerboard");

    app->Run();
    delete app;
    return 0;
}
