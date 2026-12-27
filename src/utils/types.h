#pragma once

#include <enumArray.h>
#include <sys/types.h>
#include <utils/bitops.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

enum class Piece : uint8_t { Bishop, Queen, Rook, King, Pawn, Knight, None };
enum class RaysDirection : uint8_t { North, South, East, West, NorthEast, SouthEast, NorthWest, SouthWest };
enum class Colour : uint8_t { Black, White, Both };
enum class GameProgression : uint8_t { Early, Late };

using Square = uint8_t;

constexpr size_t PieceCount = 6;
constexpr size_t ColourCount = 3;

constexpr std::array<RaysDirection, 8> ALL_DIRECTIONS = {
    RaysDirection::North,     RaysDirection::East,      RaysDirection::South,     RaysDirection::West,
    RaysDirection::NorthEast, RaysDirection::SouthEast, RaysDirection::NorthWest, RaysDirection::SouthWest};
constexpr std::array<RaysDirection, 4> ORTHOGONAL_DIRECTIONS = {RaysDirection::North, RaysDirection::East,
                                                                RaysDirection::South, RaysDirection::West};
constexpr std::array<RaysDirection, 4> DIAGONAL_DIRECTIONS = {RaysDirection::NorthEast, RaysDirection::SouthEast,
                                                              RaysDirection::NorthWest, RaysDirection::SouthWest};

constexpr std::array<Piece, PieceCount> ALL_PIECES{Piece::Bishop, Piece::Queen, Piece::Rook,
                                                   Piece::King,   Piece::Pawn,  Piece::Knight};
constexpr std::array<Piece, 3> SLIDING_PIECES{Piece::Bishop, Piece::Rook, Piece::Queen};

constexpr std::array<Colour, 2> ALL_COLOURS{Colour::White, Colour::Black};

constexpr EnumArray<int, RaysDirection, 8> DIRECTION_OFFSETS = [] {
    EnumArray<int, RaysDirection, 8> offsets{};
    offsets[RaysDirection::North] = 8;
    offsets[RaysDirection::South] = -8;
    offsets[RaysDirection::East] = 1;
    offsets[RaysDirection::West] = -1;
    offsets[RaysDirection::NorthEast] = 9;
    offsets[RaysDirection::NorthWest] = 7;
    offsets[RaysDirection::SouthEast] = -7;
    offsets[RaysDirection::SouthWest] = -9;
    return offsets;
}();

constexpr inline std::span<const RaysDirection> getSlidingPieceDirections(const Piece piece) {
    switch (piece) {
        case Piece::Bishop:
            return DIAGONAL_DIRECTIONS;
        case Piece::Rook:
            return ORTHOGONAL_DIRECTIONS;
        case Piece::Queen:
            return ALL_DIRECTIONS;
        default:
            throw std::runtime_error(
                std::format("Error: Piece enum {} is not a sliding piece", std::to_underlying(piece)));
    }
}

const std::string STARTING_FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
const int32_t MATESCORE = 30000;

class PieceList {
    public:
    EnumArray<int[16], Colour, 2> list{};
    EnumArray<int, Colour, 2> pieceCount{};
    int mapBoardLocToList[64] = {-1};

    PieceList() { std::fill(std::begin(mapBoardLocToList), std::end(mapBoardLocToList), -1); }

    void addPiece(Square square, Colour colour);
    void removePiece(Square square, Colour colour);
    void movePiece(int to, int from, Colour colour);
};

struct BitboardView {
    uint64_t bitboards[ColourCount][PieceCount] = {0ULL};

    uint64_t& operator()(Colour colour, Piece piece) {
        return bitboards[static_cast<size_t>(colour)][static_cast<size_t>(piece)];
    }

    const uint64_t& operator()(Colour colour, Piece piece) const {
        return bitboards[static_cast<size_t>(colour)][static_cast<size_t>(piece)];
    }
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

struct SearchInfo {
    std::optional<std::chrono::seconds> timeToMove = std::nullopt;
    std::optional<std::chrono::seconds> wtime = std::nullopt;
    std::optional<std::chrono::seconds> btime = std::nullopt;
    int winc = 0;
    int binc = 0;
    int movesToGo = -1;
    int depth = -1;
    bool infinite = false;
};

const std::unordered_map<char, Piece> promotionCharToPiece = {
    {'q', Piece::Queen}, {'r', Piece::Rook}, {'n', Piece::Knight}, {'b', Piece::Bishop}};

const std::unordered_map<char, Piece> notationToPieceMap = {{'k', Piece::King},   {'q', Piece::Queen},
                                                            {'r', Piece::Rook},   {'b', Piece::Bishop},
                                                            {'n', Piece::Knight}, {'p', Piece::Pawn}};

const std::unordered_map<Piece, char> pieceToNotation = {{Piece::King, 'k'},   {Piece::Queen, 'q'},
                                                         {Piece::Rook, 'r'},   {Piece::Bishop, 'b'},
                                                         {Piece::Knight, 'n'}, {Piece::Pawn, 'p'}};

constexpr int countOnes(uint64_t state);

bool onlyOnePiece(uint64_t state);
bool squareInBounds(Square square);
bool pieceWrapsTheBoard(Square square1, Square square2);

uint8_t convertPieceToBinary(Piece piece, Colour colour);

RaysDirection squaresToDirection(Square square1, Square square2);

constexpr std::span<const RaysDirection> SLIDING_DIRECTIONS(Piece piece) {
    switch (piece) {
        case Piece::Bishop:
            return DIAGONAL_DIRECTIONS;
        case Piece::Rook:
            return ORTHOGONAL_DIRECTIONS;
        case Piece::Queen:
            return ALL_DIRECTIONS;
        default:
            return {};
    }
}

constexpr Colour operator!(Colour colour) {
    if (colour == Colour::White)
        return Colour::Black;
    return Colour::White;
}

constexpr int convertLocationToRows(const Square square) {
    if (square < 0 || square > 63) {
        throw std::runtime_error("Location is out of range");
    }
    return square / 8;
}

constexpr int convertLocationToColumns(Square square) {
    assert(square >= 0 && square <= 63);
    return square % 8;
}

constexpr int convertNotationToInt(const std::string& notation) {
    int file = static_cast<int>(notation[0] - 'a');
    int rank = static_cast<int>(notation[1] - '0');

    if ((file > 7) || (file < 0) || (rank > 8) || (rank < 1)) {
        throw std::runtime_error("Notation " + notation + "is out of range ");
    }

    return (file + (rank - 1) * 8);
}

constexpr int countOnes(uint64_t state) {
    return ChessEngine::Utils::popcount64(state);
}

Colour getSquareColour(Square square);
Colour invertColour(Colour colour);
std::string convertMoveToAlgebraicNotation(Move move);
inline std::underlying_type_t<Piece> toInt(Piece piece);
Move convertAlgebraicNotationToMove(const std::string& notation);
std::vector<int> getLocationsFromBitBoard(uint64_t bitBoard);
