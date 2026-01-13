#pragma once

#include "../Registry.h"
#include "../../Render/Renderer.h"
#include "../Components/TransformComponent.h"
#include "../Components/MeshComponent.h"

class Renderer;
class ImGuiLayer;

namespace Spectra {

    class RenderSystem {
    public:
        void Update(float dt, Registry& registry, Renderer& renderer, ImGuiLayer* uiLayer = nullptr);
    };

}
