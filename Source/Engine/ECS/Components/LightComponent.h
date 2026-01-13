#pragma once

#include <glm/glm.hpp>

namespace Spectra {

    struct LightComponent {
        glm::vec3 Color{1.0f, 1.0f, 1.0f};
        float Intensity = 1.0f;
    };

}
