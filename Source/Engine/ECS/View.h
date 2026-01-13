#pragma once

#include "Registry.h"
#include <algorithm>
#include <tuple>

namespace Spectra {

    template<typename... Components>
    class View {
    public:
        View(Registry& registry) : m_Registry(registry) {
            // Collect all pools
            // In C++17/20, we can use fold expressions or tuple expansion
            // We store pointers to the SparseSets.
             ((m_Pools.push_back(registry.GetPool<Components>())), ...);
        }

        // Simple 'each' iterator
        // Func signature: void(Entity, Components&...)
        template<typename Func>
        void Each(Func func) {
            if (m_Pools.empty()) return;

            // Find the smallest pool to be the lead
            auto leadPool = m_Pools[0];
            size_t minSize = leadPool->Size();

            // Note: In a proper implementation, we'd search for the actual smallest. 
            // For MVP, we'll just check if the first one is empty.
            // Optimization: Find actual smallest pool index to minimize checks
            for (auto* pool : m_Pools) {
                if (pool->Size() < minSize) {
                    leadPool = pool;
                    minSize = pool->Size();
                }
            }
            
            // Iterate the lead pool
            const auto& entities = leadPool->Entities();
            for (Entity entity : entities) {
                if (IsMatch(entity)) {
                     // Get all components and call func
                     func(entity, m_Registry.Get<Components>(entity)...);
                }
            }
        }

    private:
        Registry& m_Registry;
        // We use ISparseSet* generically, but here we kind of know types implicitly via template
        // Actually, to call Size() and Entities(), we need the specific SparseSet<T> or a base that exposes it.
        // Problem: ISparseSet doesn't expose Size()/Entities().
        // Solution: We need to cast back inside the Registry or make ISparseSet richer.
        // For MVP simplicity: We will rely on Registry::Get<T> which does the lookup again, 
        // OR we just store the generic ISparseSet* and assume we can cast if we needed to, 
        // but wait, View needs to know if entity has component.
        
        // Let's refine: We need `Contains` which IS in ISparseSet.
        // We need `Size` and `Entities` which are NOT.
        // Let's update ISparseSet to include Size().
        
        std::vector<ISparseSet*> m_Pools;

        bool IsMatch(Entity entity) {
            for (auto* pool : m_Pools) {
                if (!pool->Contains(entity)) return false;
            }
            return true;
        }
    };

}
