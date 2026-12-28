#pragma once

#include <array>
#include <cstdint>

#include "enumArray.h"
#include "types.h"
#include "utils.h"

namespace precomputedData {

using PieceSquareTable = std::array<int16_t, 64>;
using PieceSquareTables = EnumArray<PieceSquareTable, Piece, PieceCount>;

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
constexpr EnumArray<PieceSquareTables, GameProgression, 2> pieceSquareTable = [] {
    EnumArray<PieceSquareTables, GameProgression, 2> tables{};

    tables[GameProgression::Early][Piece::Pawn] = tables[GameProgression::Late][Piece::Pawn] = {
        0,  0,  0,  0,  0,  0,  0,  0,  5,  10, 10, -20, -20, 10, 10, 5,  5, -5, -10, 0,  0,  -10,
        -5, 5,  0,  0,  0,  20, 20, 0,  0,  0,  5,  5,   10,  25, 25, 10, 5, 5,  10,  10, 20, 30,
        30, 20, 10, 10, 50, 50, 50, 50, 50, 50, 50, 50,  0,   0,  0,  0,  0, 0,  0,   0};

    tables[GameProgression::Early][Piece::Knight] = tables[GameProgression::Late][Piece::Knight] = {
        -50, -40, -30, -30, -30, -30, -40, -50, -40, -20, 0,   5,   5,   0,   -20, -40, -30, 5,   10,  15, 15, 10,
        5,   -30, -30, 0,   15,  20,  20,  15,  0,   -30, -30, 5,   15,  20,  20,  15,  5,   -30, -30, 0,  10, 15,
        15,  10,  0,   -30, -40, -20, 0,   0,   0,   0,   -20, -40, -50, -40, -30, -30, -30, -30, -40, -50};

    tables[GameProgression::Early][Piece::Bishop] = tables[GameProgression::Late][Piece::Bishop] = {
        -20, -10, -10, -10, -10, -10, -10, -20, -10, 5,   0,   0,   0,   0,   5,   -10, -10, 10,  10,  10, 10, 10,
        10,  -10, -10, 0,   10,  10,  10,  10,  0,   -10, -10, 5,   5,   10,  10,  5,   5,   -10, -10, 0,  5,  10,
        10,  5,   0,   -10, -10, 0,   0,   0,   0,   0,   0,   -10, -20, -10, -10, -10, -10, -10, -10, -20};

    tables[GameProgression::Early][Piece::Rook] = tables[GameProgression::Late][Piece::Rook] = {
        0,  0, 0, 5, 5, 0, 0, 0,  -5, 0, 0, 0, 0, 0, 0, -5, -5, 0,  0,  0,  0,  0,  0,  -5, -5, 0, 0, 0, 0, 0, 0, -5,
        -5, 0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0, -5, 5,  10, 10, 10, 10, 10, 10, 5,  0,  0, 0, 0, 0, 0, 0, 0};

    tables[GameProgression::Early][Piece::Queen] = tables[GameProgression::Late][Piece::Queen] = {
        -20, -10, -10, -5,  -5,  -10, -10, -20, -10, 0,  5,  0,   0,   0,   0,   -10, -10, 5,   5,   5,  5, 5,
        0,   -10, 0,   0,   5,   5,   5,   5,   0,   -5, -5, 0,   5,   5,   5,   5,   0,   -5,  -10, 0,  5, 5,
        5,   5,   0,   -10, -10, 0,   0,   0,   0,   0,  0,  -10, -20, -10, -10, -5,  -5,  -10, -10, -20};

    tables[GameProgression::Early][Piece::King] = {
        20,  30,  10,  0,   0,   10,  30,  20,  20,  20,  0,   0,   0,   0,   20,  20,  -10, -20, -20, -20, -20, -20,
        -20, -10, -20, -30, -30, -40, -40, -30, -30, -20, -30, -40, -40, -50, -50, -40, -40, -30, -30, -40, -40, -50,
        -50, -40, -40, -30, -30, -40, -40, -50, -50, -40, -40, -30, -30, -40, -40, -50, -50, -40, -40, -30};

    tables[GameProgression::Late][Piece::King] = {
        -50, -30, -30, -30, -30, -30, -30, -50, -30, -30, 0,   0,   0,   0,   -30, -30, -30, -10, 20,  30,  30, 20,
        -10, -30, -30, -10, 30,  40,  40,  30,  -10, -30, -30, -10, 30,  40,  40,  30,  -10, -30, -30, -10, 20, 30,
        30,  20,  -10, -30, -30, -20, -10, 0,   0,   -10, -20, -30, -50, -40, -30, -20, -20, -30, -40, -50};

    return tables;
}();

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
    RaysDirection direction = ChessEngine::Utils::squaresToDirection(to, from);
    return precomputedData::rays[direction][from] & ~precomputedData::rays[direction][to];
}
constexpr uint64_t generateKnightMoves(const Square square) {
    const int offsets[8] = {6, 10, 15, 17, -6, -10, -15, -17};
    uint64_t moves{};

    for (const int move : offsets) {
        int newLocation = square + move;

        // Check if the new location is on the board, before running helper functions

        if (newLocation < 0 || newLocation > 63)
            continue;

        using namespace ChessEngine::Utils;
        int columnDifference = distance(convertLocationToColumns(square), convertLocationToColumns(newLocation));
        int rowDifference = distance(convertLocationToRows(square), convertLocationToRows(newLocation));

        // Check the knight moves in an L shape

        if (!((columnDifference == 1 && rowDifference == 2) || (columnDifference == 2 && rowDifference == 1))) {
            continue;
        }

        moves |= (1ULL << newLocation);
    }

    return moves;
}

constexpr uint64_t generateKingMoves(const Square square) {
    const int offsets[8] = {1, 7, 8, 9, -1, -7, -8, -9};
    uint64_t moves{};

    for (const int move : offsets) {
        int newLocation = square + move;

        // Check if the new location is on the board, before running helper functions

        if (newLocation < 0 || newLocation > 63)
            continue;

        using namespace ChessEngine::Utils;
        int columnDifference = distance(convertLocationToColumns(square), convertLocationToColumns(newLocation));
        int rowDifference = distance(convertLocationToRows(square), convertLocationToRows(newLocation));

        // Check the king does not wrap around the board

        if ((columnDifference > 1) || (rowDifference > 1))
            continue;

        moves |= (1ULL << newLocation);
    }

    return moves;
}

constexpr uint64_t generateBishopMoves(const Square square) {
    uint64_t moves{};
    for (const RaysDirection direction : DIAGONAL_DIRECTIONS) {
        moves |= precomputedData::rays[direction][square];
    }
    return moves;
}

constexpr uint64_t generateRookMoves(const Square square) {
    uint64_t moves{};
    for (const RaysDirection direction : ORTHOGONAL_DIRECTIONS) {
        moves |= precomputedData::rays[direction][square];
    }
    return moves;
}

constexpr uint64_t generateQueenMoves(const Square square) {
    return generateBishopMoves(square) | generateRookMoves(square);
}

constexpr uint64_t generatePawnAttacks(const uint64_t bitboard, Colour colour) {
    return colour == Colour::White ? ((bitboard & ~fileMasks[0]) << 7) | ((bitboard & ~fileMasks[7]) << 9)
                                   : ((bitboard & ~fileMasks[0]) >> 9) | ((bitboard & ~fileMasks[7]) >> 7);
}

constexpr uint64_t generatePawnAttacks(const Square square, Colour colour) {
    return generatePawnAttacks((uint64_t)(1ULL << square), colour);
}

constexpr uint64_t generatePawnPushes(const uint64_t pawnBitboard, Colour colour) {
    return colour == Colour::White ? (pawnBitboard << 8) | (pawnBitboard & rankMasks[1]) << 16
                                   : (pawnBitboard >> 8) | (pawnBitboard & rankMasks[6]) >> 16;
}

constexpr uint64_t generatePawnPushes(const Square square, Colour colour) {
    uint64_t bitboard = 1ULL << square;
    return generatePawnPushes(bitboard, colour);
}

}  // namespace precomputedData
