#pragma once

#include <cstdint>
#include <vector>

#include "core/types.h"

struct BitboardView {
    uint64_t bitboards[ColourCount][PieceCount] = {0ULL};

    uint64_t& operator()(Colour colour, Piece piece) {
        return bitboards[static_cast<size_t>(colour)][static_cast<size_t>(piece)];
    }

    const uint64_t& operator()(Colour colour, Piece piece) const {
        return bitboards[static_cast<size_t>(colour)][static_cast<size_t>(piece)];
    }
};

inline int ctz64(uint64_t value) {
#ifdef _MSC_VER
    unsigned long index;
    if (value == 0)
        return 64;
    _BitScanForward64(&index, value);
    return static_cast<int>(index);
#else
    return __builtin_ctzll(value);
#endif
}

inline int clz64(uint64_t value) {
#ifdef _MSC_VER
    unsigned long index;
    if (value == 0)
        return 64;
    _BitScanReverse64(&index, value);
    return 63 - static_cast<int>(index);
#else
    return __builtin_clzll(value);
#endif
}

inline int popcount64(uint64_t value) {
#ifdef _MSC_VER
    return __popcnt64(value);
#else
    return __builtin_popcountll(value);
#endif
}

constexpr std::vector<Square> getLocationsFromBitBoard(uint64_t bitBoard) {
    std::vector<Square> locations = {};
    while (bitBoard) {
        Square location = static_cast<Square>(ctz64(bitBoard));
        locations.push_back(location);

        // Toggle the bit off
        bitBoard ^= (1ULL << location);
    }

    return locations;
}
