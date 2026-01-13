#pragma once

#include "Entity.h"
#include "Component.h"
#include "SparseSet.h"
#include <vector>
#include <deque>
#include <unordered_map>
#include <memory>
#include <cassert>

namespace Spectra {

    template<typename... Components> class View;

    class Registry {
    public:
        Registry() = default;
        ~Registry() = default;

        // Entity Management
        Entity CreateEntity();
        void DestroyEntity(Entity entity);
        bool IsAlive(Entity entity) const;

        // Component Management
        template<typename T, typename... Args>
        T& Emplace(Entity entity, Args&&... args) {
            assert(IsAlive(entity) && "Entity is not alive");
            return GetPool<T>()->Emplace(entity, T{std::forward<Args>(args)...});
        }
        
        // Overload for moving an existing component
        template<typename T>
        void Emplace(Entity entity, T&& component) {
            assert(IsAlive(entity) && "Entity is not alive");
            GetPool<T>()->Emplace(entity, std::move(component));
        }

        template<typename T>
        void Remove(Entity entity) {
             assert(IsAlive(entity));
             GetPool<T>()->Remove(entity);
        }

        template<typename T>
        bool Has(Entity entity) {
            if (!IsAlive(entity)) return false;
             return GetPool<T>()->Contains(entity);
        }

        template<typename T>
        T& Get(Entity entity) {
             assert(IsAlive(entity));
             return GetPool<T>()->Get(entity);
        }

        // Debug/Stats
        size_t ActiveCount() const { return m_LivingCount; }

        template<typename T>
        SparseSet<T>* GetPool() {
            ComponentTypeID typeId = ComponentType<T>::ID();
            auto it = m_Pools.find(typeId);
            
            if (it == m_Pools.end()) {
                // Create new pool
                auto pool = std::make_unique<SparseSet<T>>();
                SparseSet<T>* ptr = pool.get();
                m_Pools[typeId] = std::move(pool);
                return ptr;
            }

            return static_cast<SparseSet<T>*>(it->second.get());
        }

    private:
        // Entity Generation Storage
        // Index matches Entity Index. Value matches Entity Generation.
        std::vector<uint16_t> m_Generations;
        
        // Free Indices for reuse
        std::deque<uint32_t> m_FreeIndices;

        // Component Pools
        // Key: ComponentTypeID. Value: SparseSet<T> erased as ISparseSet
        std::unordered_map<ComponentTypeID, std::unique_ptr<ISparseSet>> m_Pools;

        size_t m_LivingCount = 0;

        // View Factory (requires View implementation, so we will define this after View is included usually, but for now strict separation)
        // We will forward components to a helper or just return.
        // To avoid circular include hell, let's keep View usage external or assume View.h is included where needed.
        // Actually, let's just allow friend access or public pools.
        // For now, GetPool is private. View needs access.
        template<typename... Components> friend class View;
    };

}
