#pragma once

#include <array>
#include <cstdint>

#include "board/board.h"
#include "core/geometery.h"
#include "core/types.h"
#include "include/enumArray.h"

using PieceSquareTable = std::array<int16_t, 64>;
using PieceSquareTables = EnumArray<PieceSquareTable, Piece, PieceCount>;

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

constexpr int16_t evaluatePieceSquare(Piece pieceType, Square square, Colour colour, GameProgression progression) {
    const bool isWhite = colour == Colour::White;
    Square relativeSquare = isWhite ? square : mirrorSquare(square);

    int16_t value = pieceSquareTable[progression][pieceType][relativeSquare];

    return isWhite ? value : -value;
}

constexpr int generateFullEval(Board& board) {
    int eval = 0;
    for (int i = 0; i < board.state.pieceList.pieceCount[Colour::White]; i++) {
        Square square = board.state.pieceList.list[Colour::White][i];
        Piece pieceType = board.getPiece(square);

        eval += PieceValues[pieceType];
        eval += evaluatePieceSquare(pieceType, square, Colour::White, GameProgression::Early);
    }

    for (int i = 0; i < board.state.pieceList.pieceCount[Colour::Black]; i++) {
        Square square = board.state.pieceList.list[Colour::Black][i];
        Piece pieceType = board.getPiece(square);

        eval -= PieceValues[pieceType];
        eval += evaluatePieceSquare(pieceType, square, Colour::Black, GameProgression::Early);
    }

    return eval;
}

constexpr void setFullEval(Board& board) {
    board.eval = generateFullEval(board);
}
