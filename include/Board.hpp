#pragma once
#include <iostream>
#include "Types.hpp"
#include <array>
#include <vector>
#include <string>
#include <random>
#include <algorithm>

class Board{
private:
    std::array<Piece, 64> m_Squares{};
    Color m_sideToMove{Color::White};
    CastlingRights m_castling{};
    Square m_enPassant{Square::None};
    int m_halfMoveClock{0};
    int m_fullMoveClock{1};
    std::vector<UndoInfo> m_history;
    std::uint64_t m_hash = 0;
public:
    inline static const std::string START_FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    Board(const std::string& fen = START_FEN);
    void clear();
    bool loadFromFEN(const std::string& fen);
    std::string ToFEN() const;
    void print() const;
    Piece pieceAt(Square sq) const;
    Color sideToMove() const;
    CastlingRights castlingRights() const;
    Square enPassant() const;
    int halfmoveClock() const;
    int fullmoveClock() const;
    void makeMove(const Move& move);
    void undoMove();
    bool isSquareAttacked(Square sq, Color byColor) const;
    bool isInCheck(Color color) const;
    bool isRepetition();
    std::uint64_t hash() const;
};