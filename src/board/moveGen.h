#pragma once

#include <cstdint>

#include "board/attacks.h"
#include "core/move.h"
#include "core/types.h"

class Board;
class Game;

// TODO not sure if this should actually be a class...
class MoveGenerator {
    private:
    Game& game;

    public:
    MoveGenerator(Game& gameParam) : game(gameParam) {}

    uint64_t getPseudoLegalMoves(Square square) const;
    uint64_t applyLegalMoveValidation(Square square, uint64_t moves) const;
    uint64_t getLegalMoves(Square square) const;
    uint64_t getPromotionMoves(Square square) const;

    uint64_t pawnPushes(Colour colour, Square square) const;
    uint64_t pawnPushes(Colour colour, uint64_t bitboard) const;

    MoveList getAllMoves() const;
    MoveList getAllCaptures() const;
};

void setCaptureScore(Move& move, Board& board);
