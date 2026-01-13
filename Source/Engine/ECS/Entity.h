#pragma once

#include <cstdint>
#include <compare>
#include <functional>

namespace Spectra {

    // 64-bit Entity Identifier
    // [48 bits Index] [16 bits Generation]
    struct Entity {
        uint64_t ID = 0;

        // Constants
        static constexpr uint64_t INDEX_MASK = 0x0000FFFFFFFFFFFF;
        static constexpr uint64_t GENERATION_MASK = 0xFFFF000000000000;
        static constexpr uint64_t GENERATION_SHIFT = 48;

        // Constructors
        constexpr Entity() = default;
        constexpr Entity(uint64_t id) : ID(id) {}
        constexpr Entity(uint32_t index, uint16_t generation) {
            ID = (uint64_t(index) & INDEX_MASK) | (uint64_t(generation) << GENERATION_SHIFT);
        }

        // Accessors
        [[nodiscard]] constexpr uint32_t Index() const { return ID & INDEX_MASK; }
        [[nodiscard]] constexpr uint16_t Generation() const { return (ID & GENERATION_MASK) >> GENERATION_SHIFT; }

        // Comparison
        auto operator<=>(const Entity&) const = default;

        // Null check
        [[nodiscard]] constexpr bool IsValid() const { return ID != 0; }
        static constexpr Entity Null() { return Entity(0); }
    };

}

// Hash support for std::unordered_map
template<>
struct std::hash<Spectra::Entity> {
    std::size_t operator()(const Spectra::Entity& entity) const noexcept {
        return std::hash<uint64_t>{}(entity.ID);
    }
};
