#pragma once

#include <cstdint>
#include <string_view>
#include <type_traits>

#include "board/attacks.h"
#include "board/moveGen.h"
#include "board/state.h"
#include "core/types.h"
#include "search/engine.h"

struct SavedData {
    uint64_t zhash{};
    int halfMoveClock{};
    int enPassantLoc{};
    bool enPassantCapture{};
    bool promotion{};
    uint8_t castlingRights{};
    Piece capturedPiece{};
};

class Board {
    public:
    BoardState state;
    bool enginePlaysWhite{};
    int historyIndex = 0;
    int eval = 0;

    bool isSquareEmpty(Square square);
    bool isCheck(Colour kingColour);
    bool isCapture(Move& move);

    Colour getColour(Square square);

    uint64_t getFriendlyPieces(Colour colour);
    // TODO
    uint64_t getEnemyPieces(Colour colour);

    static void init();
    void resetPosition();
    void makeMove(Move move);
    void unmakeMove(Move move);
    void unmakeRookCastle(Move move);
    void handleCapture(int from, int to, Colour colour);
    void handleEnpassant(int from, int to, Colour colour);
    void handlePawnMove(int from, int to, Colour colour, Piece promotionPiece, uint64_t& pawnBitBoard);
    void handleRookCastle(int newKingLoc);
    void updateCastlingRights(int from, Colour colour, Piece pieceType);
    void saveHistory();

    int scoreMove(Move& move);
    int getFirstBlocker(Square square, RaysDirection direction);

    Piece getPiece(Square square);
    std::underlying_type_t<Piece> getPieceEnum(Square square);

    SavedData history[2048] = {};
};

class Game {
    public:
    Board board;
    int ply = 0;
    MoveGenerator moveGenerator;
    AttackHandler attackHandler;
    Engine chesssir;
    SearchInfo info;

    Game() : moveGenerator(*this), attackHandler(*this), chesssir(*this) {};

    void setPosition(std::string_view fen, MoveList moves);
    bool isDraw();
    bool isTwoFoldRepition();
    bool isInsufficientMaterial();
    bool isFiftyMoveLimit();
};
