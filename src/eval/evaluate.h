#pragma once

#include "board.h"
#include "enumArray.h"
#include "precompute.h"
#include "types.h"
#include "utils.h"

void setFullEval(Board& board);

int generateFullEval(Board& board);

constexpr EnumArray<int, Piece, PieceCount> PieceValues = [] {
    EnumArray<int, Piece, PieceCount> values{};

    values[Piece::Pawn] = 100;
    values[Piece::Knight] = 320;
    values[Piece::Bishop] = 330;
    values[Piece::Rook] = 500;
    values[Piece::Queen] = 900;
    values[Piece::King] = 0;

    return values;
}();

constexpr int16_t evaluatePieceSquare(Piece pieceType, Square square, Colour colour, GameProgression progression) {
    const bool isWhite = colour == Colour::White;
    Square relativeSquare = isWhite ? square : ChessEngine::Utils::mirrorSquare(square);

    int16_t value = precomputedData::pieceSquareTable[progression][pieceType][relativeSquare];

    return isWhite ? value : -value;
}
