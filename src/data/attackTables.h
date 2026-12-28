#pragma once

#include <precompute.h>

using namespace precomputedData;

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
constexpr EnumArray<MoveTable, Colour, 2> pawnPushes = [] {
    EnumArray<MoveTable, Colour, 2> pushes{};
    for (Square square = 0; square < 64; ++square) {
        pushes[Colour::White][square] = generatePawnPushes(square, Colour::White);
        pushes[Colour::Black][square] = generatePawnPushes(square, Colour::Black);
    }
    return pushes;
}();

constexpr uint64_t AttackTables::operator[](Colour colour, Piece piece, Square square) const {
    if (piece == Piece::Pawn)
        return tables.pawnAttacks[colour][square];
    else
        return tables.attacks[piece][square];
}

inline constexpr AttackTables::MoveTables AttackTables::tables = [] {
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
