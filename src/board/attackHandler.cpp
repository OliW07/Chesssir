#include "attackHandler.h"

#include <cstdint>

#include "attackTables.h"
#include "bitops.h"
#include "board.h"
#include "moveGenerator.h"
#include "precompute.h"
#include "types.h"

using namespace precomputedData;
using namespace ChessEngine::Utils;

uint64_t AttackHandler::getAttacks(const Square square) {
    if (game.board.isSquareEmpty(square))
        return 0ULL;

    Piece piece = game.board.getPiece(square);
    Colour colour = game.board.getColour(square);
    uint64_t pieceAttacks = attackTables[colour, piece, square];

    if (piece == Piece::Pawn)
        pieceAttacks &= game.board.getEnemyPieces(colour);

    uint64_t blockingRays = 0ULL;
    uint64_t blockers = pieceAttacks & game.board.state.occupancy(Colour::Both);

    for (RaysDirection direction : SLIDING_DIRECTIONS(piece)) {
        if (!blockers)
            break;

        uint64_t blockers1Direction = blockers & rays[direction][square];

        if (!blockers1Direction)
            continue;

        int firstBlockerSquare = game.board.getFirstBlocker(square, direction);

        if (firstBlockerSquare == -1)
            continue;

        blockingRays |= rays[direction][firstBlockerSquare];
    }

    uint64_t attacks = (pieceAttacks) & (~game.board.getFriendlyPieces(colour)) & (~blockingRays);

    if (piece == Piece::Pawn && game.board.state.enPassantSquare != -1) {
        bool pieceWraps = pieceWrapsTheBoard(game.board.state.enPassantSquare, square);

        // The pawn must be diagonally next to the enpassant square to move there
        if ((game.board.getColour(square) == Colour::White &&
             ((game.board.state.enPassantSquare - 9 == square) || (game.board.state.enPassantSquare - 7 == square))) &&
            !pieceWraps) {
            attacks |= (1ULL << game.board.state.enPassantSquare);
        } else if (game.board.getColour(square) == Colour::Black &&
                   ((game.board.state.enPassantSquare + 9 == square) ||
                    (game.board.state.enPassantSquare + 7 == square)) &&
                   !pieceWraps) {
            attacks |= (1ULL << game.board.state.enPassantSquare);
        }
    }

    return attacks;
}

uint64_t AttackHandler::getAllAttacks(Colour colour) {
    uint64_t attacks = 0ULL;
    uint64_t pieceBitBoard = game.board.state.occupancy(colour);

    while (pieceBitBoard) {
        int location = ctz64(pieceBitBoard);
        pieceBitBoard &= (pieceBitBoard - 1);

        attacks |= getAttacks(location);
    }

    return attacks;
}

uint64_t AttackHandler::getAttackers(Square square, Colour attackingColour) {
    uint64_t attackers = 0ULL;

    attackers |= getPawnAttackers(square, attackingColour);
    attackers |= attackTables[attackingColour, Piece::Knight, square] &
                 game.board.state.bitboards(attackingColour, Piece::Knight);

    for (RaysDirection direction : ALL_DIRECTIONS) {
        int attackingPieceSquare = game.board.getFirstBlocker(square, direction);
        if (attackingPieceSquare == -1)
            continue;

        Piece pieceType = game.board.getPiece(attackingPieceSquare);

        if (game.board.getColour(attackingPieceSquare) != attackingColour)
            continue;

        bool straightSliding = std::ranges::contains(ORTHOGONAL_DIRECTIONS, direction);

        if ((straightSliding && ((pieceType == Piece::Rook) || pieceType == Piece::Queen)) ||
            (!straightSliding && ((pieceType == Piece::Bishop || pieceType == Piece::Queen)))) {
            attackers |= (1ULL << attackingPieceSquare);
        }
    }

    return attackers;
}

uint64_t AttackHandler::getPawnAttackers(Square square, Colour attackingColour) {
    // TODO:: getPawnAttackers could be refactored into a generic function that takes any Piece/s
    //  Check in the defending colours attack locations
    return attackTables[!attackingColour, Piece::Pawn, square] &
           game.board.state.bitboards(attackingColour, Piece::Pawn);
}

uint64_t AttackHandler::getPinnedPieces(Colour colour, bool includeEnemies) {
    uint64_t pinnedPieces = 0ULL;
    uint64_t kingLocation = ctz64(game.board.state.bitboards(colour, Piece::King));

    for (RaysDirection direction : ALL_DIRECTIONS) {
        int firstBlocker = game.board.getFirstBlocker(kingLocation, direction);
        if (firstBlocker == -1)
            continue;

        if (game.board.getColour(firstBlocker) != game.board.getColour(kingLocation) && !includeEnemies)
            continue;

        int secondBlocker = game.board.getFirstBlocker(firstBlocker, direction);
        if (secondBlocker == -1)
            continue;

        // If the second piece is also a friendly, nothing is pinned
        if (game.board.getColour(secondBlocker) == game.board.getColour(kingLocation))
            continue;

        Piece enemyPiece = game.board.getPiece(secondBlocker);

        if ((enemyPiece == Piece::Bishop || enemyPiece == Piece::Queen) &&
            (direction == RaysDirection::NorthEast || direction == RaysDirection::NorthWest ||
             direction == RaysDirection::SouthEast || direction == RaysDirection::SouthWest)) {
            pinnedPieces |= (1ULL << firstBlocker);

        } else if ((enemyPiece == Piece::Rook || enemyPiece == Piece::Queen) &&
                   (direction == RaysDirection::North || direction == RaysDirection::South ||
                    direction == RaysDirection::East || direction == RaysDirection::West)) {
            pinnedPieces |= (1ULL << firstBlocker);
        }
    }

    return pinnedPieces;
}

bool AttackHandler::isSquareAttacked(Square square, Colour attackingColour) {
    if (getPawnAttackers(square, attackingColour))
        return true;
    uint64_t enemyKnights = game.board.state.bitboards(attackingColour, Piece::Knight);
    uint64_t enemyKing = game.board.state.bitboards(attackingColour, Piece::King);
    uint64_t enemyRooks = game.board.state.bitboards(attackingColour, Piece::Rook);
    uint64_t enemyBishops = game.board.state.bitboards(attackingColour, Piece::Bishop);
    uint64_t enemyQueens = game.board.state.bitboards(attackingColour, Piece::Queen);

    if (attackTables[attackingColour, Piece::Knight, square] & enemyKnights)
        return true;
    if (attackTables[attackingColour, Piece::King, square] & enemyKing)
        return true;

    for (RaysDirection direction : DIAGONAL_DIRECTIONS) {
        int attackerSquare = game.board.getFirstBlocker(square, direction);
        if (attackerSquare == -1)
            continue;

        if ((1ULL << attackerSquare) & (enemyBishops | enemyQueens))
            return true;
    }

    for (RaysDirection direction : ORTHOGONAL_DIRECTIONS) {
        int attackerSquare = game.board.getFirstBlocker(square, direction);
        if (attackerSquare == -1)
            continue;

        if ((1ULL << attackerSquare) & (enemyRooks | enemyQueens))
            return true;
    }

    return false;
}
