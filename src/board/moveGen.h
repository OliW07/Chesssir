#pragma once

#include "board/attacks.h"
#include "core/move.h"
#include "core/types.h"

class Board;
class Game;
class MoveGenerator {
    private:
    Game& game;

    public:
    MoveGenerator(Game& gameParam) : game(gameParam) {}

    uint64_t getPseudoLegalMoves(Square square);
    uint64_t applyLegalMoveValidation(const Square square, uint64_t moves);
    uint64_t getLegalMoves(const Square square);
    uint64_t getPromotionMoves(const Square square);

    MoveList getAllMoves() const;
    MoveList getAllCaptures() const;
};

void setCaptureScore(Move& move, Board& board);
