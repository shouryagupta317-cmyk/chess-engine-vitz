#pragma once
#include <cstdint>
#include <string>
#include <string_view>

enum class Color : uint8_t {White, Black, None};
enum class PieceType : uint8_t {None, Pawn, Knight, Bishop, Rook, Queen, King};

constexpr Color opposite(Color c){
    if (c == Color::None) return Color::None;
    return (c == Color::White ? Color::Black : Color::White);
}

struct Piece{
    PieceType type = PieceType::None; 
    Color color = Color::None;
    Piece() = default;
    Piece(PieceType ctype, Color ccolor);
    bool isEmpty() const;
    bool operator==(const Piece&) const = default;
};

enum class Square : uint8_t {
    a1 = 0, b1, c1, d1, e1, f1, g1, h1,
    a2,     b2, c2, d2, e2, f2, g2, h2,
    a3,     b3, c3, d3, e3, f3, g3, h3,
    a4,     b4, c4, d4, e4, f4, g4, h4,
    a5,     b5, c5, d5, e5, f5, g5, h5,
    a6,     b6, c6, d6, e6, f6, g6, h6,
    a7,     b7, c7, d7, e7, f7, g7, h7,
    a8,     b8, c8, d8, e8, f8, g8, h8,
    None = 64
};

int fileOf(Square sq);

int rankOf(Square sq);

Square makeSquare(int file, int rank);

std::string squareToString(Square sq);

Square stringToSquare(std::string_view s);

struct CastlingRights{
    bool whiteKingSide = false;
    bool whiteQueenSide = false;
    bool blackKingSide = false;
    bool blackQueenSide = false;
    bool operator==(const CastlingRights&) const = default;
};

struct Move{
    Square from = Square::None;
    Square to = Square::None;
    PieceType promotion = PieceType::None;
    bool isEnPassant = false;
    bool isCastling = false;
    bool isNull() const;
    std::string toUciString() const;
    bool operator==(const Move&) const = default;
};

struct UndoInfo{
    Move move;
    Piece capturedPiece{};
    CastlingRights prevCastling;
    Square prevEnPassant = Square::None;
    int prevHalfmoveClock = 0;
    std::uint64_t prevHash = 0;
};