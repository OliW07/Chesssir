#pragma once

#include <types.h>

namespace ChessEngine::Utils {

constexpr Square mirrorSquare(int square) {
    return square ^ 56;
}

constexpr Square distance(Square a, Square b) {
    return a > b ? a - b : b - a;
}

constexpr RaysDirection squaresToDirection(Square to, Square from) {
    assert(to != from);
    int rowTo = convertLocationToRows(to), rowFrom = convertLocationToRows(from), colTo = convertLocationToColumns(to),
        colFrom = convertLocationToColumns(from);

    if (colTo == colFrom)
        return rowTo < rowFrom ? RaysDirection::South : RaysDirection::North;

    if (rowTo == rowFrom)
        return colTo < colFrom ? RaysDirection::West : RaysDirection::East;

    // Must be diagonal sliding
    assert(ChessEngine::Utils::distance(rowTo, rowFrom) == ChessEngine::Utils::distance(colTo, colFrom));

    if (rowTo < rowFrom && colTo > colFrom)
        return RaysDirection::SouthEast;

    if (rowTo < rowFrom && colTo < colFrom)
        return RaysDirection::SouthWest;

    if (rowTo > rowFrom && colTo > colFrom)
        return RaysDirection::NorthEast;

    return RaysDirection::NorthWest;
}

}  // namespace ChessEngine::Utils
