#pragma once

#include <array>
#include <cstdint>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <utility>

enum class Piece : uint8_t { Bishop, Queen, Rook, King, Pawn, Knight, None };
enum class RaysDirection : uint8_t { North, South, East, West, NorthEast, SouthEast, NorthWest, SouthWest };
enum class Colour : uint8_t { Black, White, Both };
enum class GameProgression : uint8_t { Early, Late };

using Square = uint8_t;

constexpr size_t PieceCount = 6;
constexpr size_t ColourCount = 3;

constexpr std::array<Piece, PieceCount> ALL_PIECES{Piece::Bishop, Piece::Queen, Piece::Rook,
                                                   Piece::King,   Piece::Pawn,  Piece::Knight};
constexpr std::array<Piece, 3> SLIDING_PIECES{Piece::Bishop, Piece::Rook, Piece::Queen};

constexpr std::array<Colour, 2> ALL_COLOURS{Colour::White, Colour::Black};

constexpr std::array<RaysDirection, 8> ALL_DIRECTIONS = {
    RaysDirection::North,     RaysDirection::East,      RaysDirection::South,     RaysDirection::West,
    RaysDirection::NorthEast, RaysDirection::SouthEast, RaysDirection::NorthWest, RaysDirection::SouthWest};

constexpr std::array<RaysDirection, 4> ORTHOGONAL_DIRECTIONS = {RaysDirection::North, RaysDirection::East,
                                                                RaysDirection::South, RaysDirection::West};

constexpr std::array<RaysDirection, 4> DIAGONAL_DIRECTIONS = {RaysDirection::NorthEast, RaysDirection::SouthEast,
                                                              RaysDirection::NorthWest, RaysDirection::SouthWest};

constexpr std::string_view STARTING_FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
constexpr int32_t MATESCORE = 30000;

// TODO unorderded_map -> constexpr switch

const std::unordered_map<char, Piece> promotionCharToPiece = {
    {'q', Piece::Queen}, {'r', Piece::Rook}, {'n', Piece::Knight}, {'b', Piece::Bishop}};

const std::unordered_map<char, Piece> notationToPieceMap = {{'k', Piece::King},   {'q', Piece::Queen},
                                                            {'r', Piece::Rook},   {'b', Piece::Bishop},
                                                            {'n', Piece::Knight}, {'p', Piece::Pawn}};

const std::unordered_map<Piece, char> pieceToNotation = {{Piece::King, 'k'},   {Piece::Queen, 'q'},
                                                         {Piece::Rook, 'r'},   {Piece::Bishop, 'b'},
                                                         {Piece::Knight, 'n'}, {Piece::Pawn, 'p'}};

constexpr std::underlying_type_t<Piece> toInt(Piece piece) {
    return std::to_underlying(piece);
}

constexpr uint8_t encodePiece(Piece piece, Colour colour) {
    return colour == Colour::White ? toInt(piece) : toInt(piece) + 8;
}

constexpr Colour operator!(Colour colour) {
    if (colour == Colour::White)
        return Colour::Black;
    return Colour::White;
}
