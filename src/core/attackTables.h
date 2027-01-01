#pragma once

#include <array>
#include <cstdint>

#include "core/geometery.h"
#include "core/types.h"

using MoveTable = std::array<uint64_t, 64>;

class AttackTables {
    public:
    constexpr uint64_t operator[](Colour colour, Piece piece, Square square) const;

    private:
    struct MoveTables {
        EnumArray<MoveTable, Piece, PieceCount> attacks{};
        EnumArray<MoveTable, Colour, 2> pawnAttacks{};
    };
    static const MoveTables tables;
};

constexpr AttackTables attackTables{};

constexpr uint64_t generateKnightMoves(const Square square) {
    const int offsets[8] = {6, 10, 15, 17, -6, -10, -15, -17};
    uint64_t moves{};

    for (const int move : offsets) {
        int newLocation = square + move;

        // Check if the new location is on the board, before running helper functions

        if (newLocation < 0 || newLocation > 63)
            continue;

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
        moves |= rays[direction][square];
    }
    return moves;
}

constexpr uint64_t generateRookMoves(const Square square) {
    uint64_t moves{};
    for (const RaysDirection direction : ORTHOGONAL_DIRECTIONS) {
        moves |= rays[direction][square];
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

constexpr uint64_t AttackTables::operator[](Colour colour, Piece piece, Square square) const {
    if (piece == Piece::Pawn)
        return tables.pawnAttacks[colour][square];
    else
        return tables.attacks[piece][square];
}

constexpr AttackTables::MoveTables AttackTables::tables = [] {
    MoveTables tables{};
    for (Square square = 0; square < 64; ++square) {
        tables.attacks[Piece::Bishop][square] = generateBishopMoves(square);
        tables.attacks[Piece::Knight][square] = generateKnightMoves(square);
        tables.attacks[Piece::King][square] = generateKingMoves(square);
        tables.attacks[Piece::Queen][square] = generateQueenMoves(square);
        tables.attacks[Piece::Rook][square] = generateRookMoves(square);
        tables.pawnAttacks[Colour::White][square] = generatePawnAttacks(square, Colour::White);
        tables.pawnAttacks[Colour::Black][square] = generatePawnAttacks(square, Colour::Black);
    }
    return tables;
}();
