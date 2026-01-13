#include "Shader.h"
#include "../Core/Log.h"
#include <fstream>
#include <iostream>

namespace Spectra {

    VkShaderModule Shader::LoadModule(VkDevice device, const std::string& filepath) {
        auto code = ReadFile(filepath);
        if (code.empty()) return VK_NULL_HANDLE;

        VkShaderModuleCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        createInfo.codeSize = code.size();
        createInfo.pCode = reinterpret_cast<const uint32_t*>(code.data());

        VkShaderModule shaderModule;
        if (vkCreateShaderModule(device, &createInfo, nullptr, &shaderModule) != VK_SUCCESS) {
             Log::Error("Failed to create shader module: " + filepath);
             return VK_NULL_HANDLE;
        }

        return shaderModule;
    }

    std::vector<char> Shader::ReadFile(const std::string& filename) {
        std::ifstream file(filename, std::ios::ate | std::ios::binary);

        if (!file.is_open()) {
             Log::Error("Failed to open file: " + filename);
             return {};
        }

        size_t fileSize = (size_t) file.tellg();
        std::vector<char> buffer(fileSize);

        file.seekg(0);
        file.read(buffer.data(), fileSize);
        file.close();

        return buffer;
    }

}
