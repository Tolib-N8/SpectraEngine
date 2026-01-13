#pragma once

#include <cstdint>

namespace Spectra {

    using ComponentTypeID = uint32_t;

    // Internal counter for generating unique IDs per component type
    namespace Internal {
        inline ComponentTypeID GetNextComponentID() {
            static ComponentTypeID GlobalIDCounter = 0;
            return GlobalIDCounter++;
        }
    }

    // Templated access to get a unique ID for type T
    template<typename T>
    class ComponentType {
    public:
        static ComponentTypeID ID() {
            static ComponentTypeID TypeID = Internal::GetNextComponentID();
            return TypeID;
        }
    };

}
