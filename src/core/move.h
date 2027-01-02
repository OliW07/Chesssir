#pragma once

#include <cstdint>

#include "core/types.h"

struct Move {
    bool nullMove = false;
    uint8_t to{};
    uint8_t from{};
    Piece promotionPiece = Piece::None;
    int orderScore = 0;

    bool operator==(const Move& otherMove) {
        return (nullMove == otherMove.nullMove && to == otherMove.to && from == otherMove.from &&
                promotionPiece == otherMove.promotionPiece);
    }
};

struct MoveList {
    Move moves[256];
    int count = 0;

    inline void add(const Move& move) {
        if (count < 256) {
            moves[count++] = move;
        }
    }

    inline void setBestMove(const Move& bestMove) {
        for (int i = 0; i < count; i++) {
            if (moves[i] == bestMove) {
                moves[i].orderScore = 100000;
                break;
            }
        }
    }

    inline void sortNext(int currentIdx) {
        int bestScore = -1;
        int bestIndex = currentIdx;

        for (int i = currentIdx; i < count; i++) {
            if (moves[i].orderScore > bestScore) {
                bestScore = moves[i].orderScore;
                bestIndex = i;
            }
        }
        // Swap the best one found into the current slot
        std::swap(moves[currentIdx], moves[bestIndex]);
    }

    Move* begin() { return moves; };
    Move* end() { return moves + count; };
};
