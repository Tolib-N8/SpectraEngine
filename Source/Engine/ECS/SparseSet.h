#pragma once

#include "Entity.h"
#include "../Core/Log.h"
#include <vector>
#include <optional>
#include <cassert>
#include <limits>

namespace Spectra {

    // Type-erased interface for deleting components from Registry
    class ISparseSet {
    public:
        virtual ~ISparseSet() = default;
        virtual void Remove(Entity entity) = 0;
        virtual bool Contains(Entity entity) const = 0;
        virtual size_t Size() const = 0;
        virtual const std::vector<Entity>& Entities() const = 0;
    };

    template<typename T>
    class SparseSet : public ISparseSet {
    public:
        T& Emplace(Entity entity, T&& component) {
            if (Contains(entity)) {
                // Determine if we want to overwrite or assert.
                // For now, overwrite
                m_Components[m_Sparse[entity.Index()]] = std::move(component);
                return m_Components[m_Sparse[entity.Index()]];
            }

            size_t denseIndex = m_Components.size();
            uint32_t entityIndex = entity.Index();

            // Resize sparse array if needed
            if (entityIndex >= m_Sparse.size()) {
                m_Sparse.resize(entityIndex + 1, NullIndex);
            }

            m_Sparse[entityIndex] = denseIndex;
            m_Components.push_back(std::move(component));
            m_Entities.push_back(entity);
            
            return m_Components.back();
        }

        void Remove(Entity entity) override {
            if (!Contains(entity)) return;

            uint32_t entityIndex = entity.Index();
            size_t denseIndex = m_Sparse[entityIndex];
            size_t lastIndex = m_Components.size() - 1;

            // Swap with last element to keep dense array packed
            if (denseIndex != lastIndex) {
                 Entity lastEntity = m_Entities[lastIndex];
                 
                 // Move component
                 m_Components[denseIndex] = std::move(m_Components[lastIndex]);
                 // Move entity key
                 m_Entities[denseIndex] = lastEntity;
                 
                 // Update sparse map for the swapped entity
                 m_Sparse[lastEntity.Index()] = denseIndex;
            }

            // Remove last
            m_Components.pop_back();
            m_Entities.pop_back();
            m_Sparse[entityIndex] = NullIndex;
        }

        
        // ISparseSet Overrides
        bool Contains(Entity entity) const override {
            uint32_t index = entity.Index();
            return index < m_Sparse.size() && m_Sparse[index] != NullIndex;
        }
        
        size_t Size() const override { return m_Entities.size(); }
        const std::vector<Entity>& Entities() const override { return m_Entities; }

        // Specific Typed access
        T& Get(Entity entity) {
            assert(Contains(entity));
            return m_Components[m_Sparse[entity.Index()]];
        }

    private:
        std::vector<T> m_Components; // Dense data
        std::vector<Entity> m_Entities; // Map DenseIndex -> Entity
        std::vector<size_t> m_Sparse; // Map EntityIndex -> DenseIndex

        static constexpr size_t NullIndex = std::numeric_limits<size_t>::max();
    };

}
