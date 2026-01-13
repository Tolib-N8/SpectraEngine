#pragma once

#include <iostream>
#include <memory>
#include <string>

// Platform Detection
#if defined(_WIN32)
    #ifdef SPECTRA_BUILD_DLL
        #define SPECTRA_API __declspec(dllexport)
    #else
        #define SPECTRA_API __declspec(dllimport)
    #endif
#else
    #define SPECTRA_API __attribute__((visibility("default")))
#endif

namespace Spectra {

    class SPECTRA_API Log {
    public:
        static void Init();
        
        template<typename... Args>
        static void Info(const std::string& fmt, Args&&... args) {
            // Simple stdout for basic MVP
            std::cout << "[Spectra] [INFO] " << fmt << std::endl;
        }

        template<typename... Args>
        static void Error(const std::string& fmt, Args&&... args) {
             std::cerr << "[Spectra] [ERROR] " << fmt << std::endl;
        }
    };

}
