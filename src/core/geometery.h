#pragma once

#include <array>
#include <cassert>
#include <cstdint>
#include <span>

#include "core/types.h"
#include "include/enumArray.h"

constexpr std::array<uint64_t, 8> rankMasks = {
    0x00000000000000FFULL,  // 1
    0x000000000000FF00ULL,  // 2
    0x0000000000FF0000ULL,  // 3
    0x00000000FF000000ULL,  // 4
    0x000000FF00000000ULL,  // 5
    0x0000FF0000000000ULL,  // 6
    0x00FF000000000000ULL,  // 7
    0xFF00000000000000ULL,  // 8
};

constexpr std::array<uint64_t, 8> fileMasks = {
    0x0101010101010101ULL,  // A
    0x0202020202020202ULL,  // B
    0x0404040404040404ULL,  // C
    0x0808080808080808ULL,  // D
    0x1010101010101010ULL,  // E
    0x2020202020202020ULL,  // F
    0x4040404040404040ULL,  // G
    0x8080808080808080ULL   // H
};

// --- Iscolated square helpers --- //

constexpr Square mirrorSquare(int square) {
    return square ^ 56;
}

constexpr Square distance(Square a, Square b) {
    return a > b ? a - b : b - a;
}

constexpr int convertLocationToRows(const Square square) {
    assert(square < 64);
    return square / 8;
}

constexpr int convertLocationToColumns(Square square) {
    assert(square < 64);
    return square % 8;
}

constexpr bool squareInBounds(Square square) {
    return (square >= 0 && square <= 63);
}

// --- Positional square calculations --- //

constexpr EnumArray<int, RaysDirection, 8> DIRECTION_OFFSETS = [] {
    EnumArray<int, RaysDirection, 8> offsets{};
    offsets[RaysDirection::North] = 8;
    offsets[RaysDirection::South] = -8;
    offsets[RaysDirection::East] = 1;
    offsets[RaysDirection::West] = -1;
    offsets[RaysDirection::NorthEast] = 9;
    offsets[RaysDirection::NorthWest] = 7;
    offsets[RaysDirection::SouthEast] = -7;
    offsets[RaysDirection::SouthWest] = -9;
    return offsets;
}();

constexpr std::span<const RaysDirection> SLIDING_DIRECTIONS(Piece piece) {
    switch (piece) {
        case Piece::Bishop:
            return DIAGONAL_DIRECTIONS;
        case Piece::Rook:
            return ORTHOGONAL_DIRECTIONS;
        case Piece::Queen:
            return ALL_DIRECTIONS;
        default:
            return {};
    }
}

constexpr bool pieceWrapsTheBoard(Square square1, Square square2) {
    int columnsDifference = distance(convertLocationToColumns(square1), convertLocationToColumns(square2));
    int rowsDifference = distance(convertLocationToRows(square1), convertLocationToRows(square2));

    return !((columnsDifference < 2) && (rowsDifference < 2));
}

constexpr Colour getSquareColour(Square square) {
    int rows = convertLocationToRows(square);
    int columns = convertLocationToColumns(square);

    if (rows % 2 == 0) {
        if (columns % 2 == 0)
            return Colour::Black;
        return Colour::White;
    }

    if (columns % 2 == 0)
        return Colour::White;

    return Colour::Black;
}

constexpr RaysDirection squaresToDirection(Square to, Square from) {
    assert(to != from);
    int rowTo = convertLocationToRows(to), rowFrom = convertLocationToRows(from), colTo = convertLocationToColumns(to),
        colFrom = convertLocationToColumns(from);

    if (colTo == colFrom)
        return rowTo < rowFrom ? RaysDirection::South : RaysDirection::North;

    if (rowTo == rowFrom)
        return colTo < colFrom ? RaysDirection::West : RaysDirection::East;

    // Must be diagonal sliding
    assert(distance(rowTo, rowFrom) == distance(colTo, colFrom));

    if (rowTo < rowFrom && colTo > colFrom)
        return RaysDirection::SouthEast;

    if (rowTo < rowFrom && colTo < colFrom)
        return RaysDirection::SouthWest;

    if (rowTo > rowFrom && colTo > colFrom)
        return RaysDirection::NorthEast;

    return RaysDirection::NorthWest;
}

// --- Rays --- //

constexpr EnumArray<uint64_t[64], RaysDirection, 8> rays = [] {
    EnumArray<uint64_t[64], RaysDirection, 8> res{};
    for (Square square = 0; square < 64; ++square) {
        for (RaysDirection direction : ALL_DIRECTIONS) {
            Square current = square;
            const int offset = DIRECTION_OFFSETS[direction];
            uint64_t bitboard{};

            auto hitEdgeOfBoard = [direction](Square location) {
                int row = convertLocationToRows(location), col = convertLocationToColumns(location);
                return (direction == RaysDirection::North && row == 7) ||
                       (direction == RaysDirection::South && row == 0) ||
                       (direction == RaysDirection::East && col == 7) ||
                       (direction == RaysDirection::West && col == 0) ||
                       (direction == RaysDirection::NorthEast && (row == 7 || col == 7)) ||
                       (direction == RaysDirection::NorthWest && (row == 7 || col == 0)) ||
                       (direction == RaysDirection::SouthEast && (row == 0 || col == 7)) ||
                       (direction == RaysDirection::SouthWest && (row == 0 || col == 0));
            };

            while (!hitEdgeOfBoard(current)) {
                current += offset;
                bitboard |= (1ULL << current);
            }

            res[direction][square] = bitboard;
        }
    }
    return res;
}();

constexpr uint64_t getRay(Square to, Square from) {
    RaysDirection direction = squaresToDirection(to, from);
    return rays[direction][from] & ~rays[direction][to];
}
