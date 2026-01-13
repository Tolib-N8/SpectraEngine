#pragma once

#include "../../Render/Camera.h"

namespace Spectra {

    struct CameraComponent {
        Camera CameraInstance;
        bool IsPrimary = true;
    };

}
