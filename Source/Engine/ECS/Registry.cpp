#include "Registry.h"
#include "../Core/Log.h"

namespace Spectra {

    Entity Registry::CreateEntity() {
        uint32_t index;

        if (!m_FreeIndices.empty()) {
            // Reuse an old index
            index = m_FreeIndices.front();
            m_FreeIndices.pop_front();
        } else {
            // New index
            m_Generations.push_back(0); // Generation 0 for new slots
            index = static_cast<uint32_t>(m_Generations.size() - 1);
        }

        m_LivingCount++;
        // Construct entity with current generation
        return Entity(index, m_Generations[index]);
    }

    void Registry::DestroyEntity(Entity entity) {
        const uint32_t index = entity.Index();

        // Validation
        if (index >= m_Generations.size()) {
            return; // Out of bounds
        }
        
        // Check if generation matches (is it the same entity?)
        if (m_Generations[index] != entity.Generation()) {
            return; // Already destroyed or reused
        }

        // Increment generation to invalidate existing handles
        m_Generations[index]++;
        
        // Remove from all component pools
        for (auto& [typeId, pool] : m_Pools) {
            if (pool->Contains(entity)) {
                pool->Remove(entity);
            }
        }

        // Mark for reuse
        m_FreeIndices.push_back(index);
        m_LivingCount--;
    }

    bool Registry::IsAlive(Entity entity) const {
        if (entity.Index() >= m_Generations.size()) return false;
        return m_Generations[entity.Index()] == entity.Generation();
    }

}
