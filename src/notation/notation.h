#pragma once

#include <stdexcept>
#include <string>

#include "core/geometery.h"
#include "core/move.h"
#include "core/types.h"

constexpr int convertNotationToInt(const std::string& notation) {
    int file = static_cast<int>(notation[0] - 'a');
    int rank = static_cast<int>(notation[1] - '0');

    if ((file > 7) || (file < 0) || (rank > 8) || (rank < 1)) {
        throw std::runtime_error("Notation " + notation + "is out of range ");
    }

    return (file + (rank - 1) * 8);
}

constexpr Move convertAlgebraicNotationToMove(const std::string& notation) {
    if (notation.length() < 4 || notation.length() > 5)
        return {};

    std::string from = notation.substr(0, 2);
    std::string to = notation.substr(2, 2);

    Piece promotionPiece = Piece::None;

    Move move;

    // TODO this sucks

    try {
        if (notation.length() == 5) {
            promotionPiece = promotionCharToPiece.at(notation[4]);
        }

        move.to = convertNotationToInt(to);
        move.from = convertNotationToInt(from);
        move.promotionPiece = promotionPiece;

        return move;

    } catch (...) {
        move.nullMove = true;
        return move;
    }
}

constexpr std::string convertMoveToAlgebraicNotation(Move move) {
    // Check for invalid moves (null moves or uninitialized moves)
    if (move.nullMove || move.from > 63 || move.to > 63) {
        return "0000";  // Return null move notation for invalid moves
    }

    char numberTo = convertLocationToRows(move.to) + '1';
    char letterTo = convertLocationToColumns(move.to) + 'a';

    char numberFrom = convertLocationToRows(move.from) + '1';
    char letterFrom = convertLocationToColumns(move.from) + 'a';

    std::string result = std::string() + letterFrom + numberFrom + letterTo + numberTo;

    if (move.promotionPiece != Piece::None)
        result += pieceToNotation.at(move.promotionPiece);

    return result;
}
