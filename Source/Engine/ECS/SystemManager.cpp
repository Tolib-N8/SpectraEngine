#include "SystemManager.h"

namespace Spectra {

    void SystemManager::RegisterSystem(SystemFunc system) {
        m_Systems.push_back(std::move(system));
    }

    void SystemManager::Update(float dt) {
        for (auto& system : m_Systems) {
            system(dt);
        }
    }

}
