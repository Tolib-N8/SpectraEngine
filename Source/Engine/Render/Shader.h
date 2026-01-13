#pragma once

#include <vulkan/vulkan.h>
#include <string>
#include <vector>

namespace Spectra {

    class Shader {
    public:
        static VkShaderModule LoadModule(VkDevice device, const std::string& filepath);
        static std::vector<char> ReadFile(const std::string& filename);
    };

}
