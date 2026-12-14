#include "Evaluator.hpp"
#include "Board.hpp"
#include <array>

namespace{
    int pieceValue(PieceType type){
        switch (type){
            case PieceType::Pawn :
                return 100;
            case PieceType::Knight :
                return 320;
            case PieceType::Bishop :
                return 330;
            case PieceType::Rook :
                return 500;
            case PieceType::Queen :
                return 900;
            default :
                return 0;
        }
    }
    constexpr std::array<int, 64> PAWN_TABLE = {
     0,  0,  0,  0,  0,  0,  0,  0,
    50, 50, 50, 50, 50, 50, 50, 50,
    10, 10, 20, 30, 30, 20, 10, 10,
     5,  5, 10, 25, 25, 10,  5,  5,
     0,  0,  0, 20, 20,  0,  0,  0,
     5, -5,-10,  0,  0,-10, -5,  5,
     5, 10, 10,-20,-20, 10, 10,  5,
     0,  0,  0,  0,  0,  0,  0,  0
};

constexpr std::array<int, 64> KNIGHT_TABLE = {
    -50,-40,-30,-30,-30,-30,-40,-50,
    -40,-20,  0,  0,  0,  0,-20,-40,
    -30,  0, 10, 15, 15, 10,  0,-30,
    -30,  5, 15, 20, 20, 15,  5,-30,
    -30,  0, 15, 20, 20, 15,  0,-30,
    -30,  5, 10, 15, 15, 10,  5,-30,
    -40,-20,  0,  5,  5,  0,-20,-40,
    -50,-40,-30,-30,-30,-30,-40,-50
};

constexpr std::array<int, 64> BISHOP_TABLE = {
    -20,-10,-10,-10,-10,-10,-10,-20,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -10,  0,  5, 10, 10,  5,  0,-10,
    -10,  5,  5, 10, 10,  5,  5,-10,
    -10,  0, 10, 10, 10, 10,  0,-10,
    -10, 10, 10, 10, 10, 10, 10,-10,
    -10,  5,  0,  0,  0,  0,  5,-10,
    -20,-10,-10,-10,-10,-10,-10,-20
};

constexpr std::array<int, 64> ROOK_TABLE = {
      0,  0,  0,  0,  0,  0,  0,  0,
      5, 10, 10, 10, 10, 10, 10,  5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
      0,  0,  0,  5,  5,  0,  0,  0
};

constexpr std::array<int, 64> QUEEN_TABLE = {
    -20,-10,-10, -5, -5,-10,-10,-20,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -10,  0,  5,  5,  5,  5,  0,-10,
     -5,  0,  5,  5,  5,  5,  0, -5,
     -5,  0,  5,  5,  5,  5,  0, -5,
    -10,  0,  5,  5,  5,  5,  0,-10,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -20,-10,-10, -5, -5,-10,-10,-20
};

constexpr std::array<int, 64> KING_TABLE = {
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -20,-30,-30,-40,-40,-30,-30,-20,
    -10,-20,-20,-20,-20,-20,-20,-10,
     20, 20,  0,  0,  0,  0, 20, 20,
     20, 30, 10,  0,  0, 10, 30, 20
};
}

int MaterialEvaluator::evaluate(const Board& board) const {
    int eval = 0;
    for (int i = 0; i < 64; i++){
        Square sq = static_cast<Square>(i);
        Piece p = board.pieceAt(sq);
        if (p.type == PieceType::None) continue;
        if (p.color == Color::White){
            eval += pieceValue(p.type);
        }
        else{
            eval -= pieceValue(p.type);
        }
    }
    if (board.sideToMove() == Color::White) return eval;
    else return -eval;
}

int PsqtEvaluator::evaluate(const Board& board) const {
    int eval = 0;
    for (int rank = 0; rank < 8; rank++){
        for (int file = 0; file < 8; file++){
            Piece p = board.pieceAt(makeSquare(file, rank));
            int sq;
            if (p.color == Color::White){
                sq = 8 * (7 - rank) + file;
            }
            else{
                sq = 8 * rank + file;
            }
            if (p.type == PieceType::Pawn){
                if (p.color == Color::White) eval += pieceValue(p.type) + PAWN_TABLE[sq];
                else eval -= pieceValue(p.type) + PAWN_TABLE[sq];
            }
            else if (p.type == PieceType::Knight){
                if (p.color == Color::White) eval += pieceValue(p.type) + KNIGHT_TABLE[sq];
                else eval -= pieceValue(p.type) + KNIGHT_TABLE[sq];
            }
            else if (p.type == PieceType::Bishop){
                if (p.color == Color::White) eval += pieceValue(p.type) + BISHOP_TABLE[sq];
                else eval -= pieceValue(p.type) + BISHOP_TABLE[sq];
            }
            else if (p.type == PieceType::Rook){
                if (p.color == Color::White) eval += pieceValue(p.type) + ROOK_TABLE[sq];
                else eval -= pieceValue(p.type) + ROOK_TABLE[sq];
            }
            else if (p.type == PieceType::Queen){
                if (p.color == Color::White) eval += pieceValue(p.type) + QUEEN_TABLE[sq];
                else eval -= pieceValue(p.type) + QUEEN_TABLE[sq];
            }
            else if (p.type == PieceType::King){
                if (p.color == Color::White) eval += KING_TABLE[sq];
                else eval -= KING_TABLE[sq];  
            }
        }
    }
    if (board.sideToMove() == Color::White) return eval;
    else return -eval;
}

