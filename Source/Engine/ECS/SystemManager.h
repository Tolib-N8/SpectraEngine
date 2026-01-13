#pragma once

#include <vector>
#include <functional>

namespace Spectra {

    class SystemManager {
    public:
        using SystemFunc = std::function<void(float)>;

        void RegisterSystem(SystemFunc system);
        void Update(float dt);

    private:
        std::vector<SystemFunc> m_Systems;
    };

}
