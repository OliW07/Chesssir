#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iterator>

#include "core/bitboard.h"
#include "core/types.h"
#include "include/enumArray.h"

class PieceList {
    public:
    EnumArray<int[16], Colour, 2> list{};
    EnumArray<int, Colour, 2> pieceCount{};
    int mapBoardLocToList[64] = {-1};

    PieceList() { std::fill(std::begin(mapBoardLocToList), std::end(mapBoardLocToList), -1); }

    constexpr void addPiece(Square square, Colour colour);
    constexpr void removePiece(Square square, Colour colour);
    constexpr void movePiece(int to, int from, Colour colour);
};

struct Occupancy {
    uint64_t bitboards[ColourCount]{};
    uint64_t& operator()(Colour colour) { return bitboards[static_cast<size_t>(colour)]; }
};

struct BoardState {
    // TODO: uint8 -> 'PackedPiece'
    // least three significant bits represent the pieceType enum 0-5 for each piece,
    // the 4th represents colour, white = 0
    std::array<uint8_t, 64> mailBox = {};
    PieceList pieceList{};
    Occupancy occupancy{};
    BitboardView bitboards{};

    uint64_t zhash = 0ULL;
    int enPassantSquare = -1;
    int halfMoveClock = 0;
    int fullMoveClock = 0;
    bool whiteToMove = 0;
    bool whiteStarts = 1;
    uint8_t castlingRights = 0;
};

constexpr void PieceList::addPiece(Square square, Colour colour) {
    assert(pieceCount[colour] <= 16);
    list[colour][pieceCount[colour]] = square;
    mapBoardLocToList[square] = pieceCount[colour];
    pieceCount[colour]++;
}

constexpr void PieceList::removePiece(Square square, Colour colour) {
    int listIndex = mapBoardLocToList[square];

    // Swap current index with last index, to keep O(1)
    list[colour][listIndex] = list[colour][pieceCount[colour] - 1];

    mapBoardLocToList[list[colour][listIndex]] = listIndex;

    pieceCount[colour]--;

    mapBoardLocToList[square] = -1;
}

constexpr void PieceList::movePiece(int to, int from, Colour colour) {
    int listIndex = mapBoardLocToList[from];
    list[colour][listIndex] = to;
    mapBoardLocToList[from] = -1;
    mapBoardLocToList[to] = listIndex;
}
