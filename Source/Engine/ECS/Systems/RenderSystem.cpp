#include "RenderSystem.h"
#include "../Components/CameraComponent.h"
#include "../Components/LightComponent.h"
#include <glm/gtc/matrix_transform.hpp>

namespace Spectra {

    void RenderSystem::Update(float dt, Registry& registry, Renderer& renderer, ImGuiLayer* uiLayer) {
        // Find Primary Camera
        Camera* activeCamera = nullptr;
        
        auto* cameraPool = registry.GetPool<CameraComponent>();
        const auto& camEntities = cameraPool->Entities();
        
        for (const auto& entity : camEntities) {
            auto& camComp = cameraPool->Get(entity);
            if (camComp.IsPrimary) {
                activeCamera = &camComp.CameraInstance;
                
                // Sync Transform if exists
                if (registry.Has<TransformComponent>(entity)) {
                    auto& transform = registry.Get<TransformComponent>(entity);
                    activeCamera->SetPosition(transform.Position);
                    activeCamera->SetRotation(transform.Rotation);
                }
                break;
            }
        }
        
        glm::mat4 view(1.0f);
        glm::mat4 proj(1.0f);
        
        if (activeCamera) {
            view = activeCamera->GetViewMatrix();
            proj = activeCamera->GetProjectionMatrix();
        } else {
             // Fallback
             view = glm::lookAt(glm::vec3(0.0f, 0.0f, 5.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
             proj = glm::perspective(glm::radians(45.0f), 16.0f/9.0f, 0.1f, 1000.0f);
             proj[1][1] *= -1;
        }

        // Find Light Source
        glm::vec3 lightPos(0.0f, 5.0f, 0.0f);
        glm::vec3 lightColor(1.0f, 1.0f, 1.0f);
        
        auto* lightPool = registry.GetPool<LightComponent>();
        if (lightPool && !lightPool->Entities().empty()) {
             auto lightEntity = lightPool->Entities()[0]; // Take first light
             auto& lightComp = lightPool->Get(lightEntity);
             lightColor = lightComp.Color * lightComp.Intensity;
             
             if (registry.Has<TransformComponent>(lightEntity)) {
                 lightPos = registry.Get<TransformComponent>(lightEntity).Position;
             }
        }
        
        glm::vec3 viewPos = activeCamera ? activeCamera->GetPosition() : glm::vec3(0.0f);

        if (!renderer.BeginFrame(view, proj)) {
            return;
        }

        auto* meshPool = registry.GetPool<MeshComponent>();
        const auto& entities = meshPool->Entities();

        for (const auto& entity : entities) {
            if (registry.Has<TransformComponent>(entity)) {
                auto& mesh = meshPool->Get(entity);
                auto& transform = registry.Get<TransformComponent>(entity);
                
                PushConstantData push{};
                push.model = transform.GetTransform();
                push.lightPos = lightPos;
                push.viewPos = viewPos;
                push.lightColor = lightColor;
                
                renderer.DrawEntity(mesh.ModelPath, mesh.TexturePath, push);
            }
        }
        
        if (uiLayer) {
            renderer.DrawGUI(uiLayer);
        }
        
        renderer.EndFrame();
    }

}
