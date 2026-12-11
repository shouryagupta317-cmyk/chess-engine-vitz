#include "Evaluator.hpp"
#include "Board.hpp"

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

