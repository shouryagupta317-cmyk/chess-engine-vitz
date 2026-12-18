#include "Evaluator.hpp"
#include "Board.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <stdexcept>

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

NeuralEvaluator::NeuralEvaluator(const std::string& weightsPath){
    m_w1.resize(768 * 128);
    m_b1.resize(128);
    m_w2.resize(128 * 32);
    m_b2.resize(32);
    m_w3.resize(32);
    std::ifstream in(weightsPath, std::ios::binary);
    if (!in){
        throw std::runtime_error("error opening weights file\n");
    }
    auto readFloats = [&](float* dest, std::size_t count){
        in.read(reinterpret_cast<char*>(dest), static_cast<std::streamsize>(count * sizeof(float)));
        if (!in){
            throw std::runtime_error("unexpected eof\n");
        }
    };
    readFloats(m_w1.data(), m_w1.size());
    readFloats(m_b1.data(), m_b1.size());
    readFloats(m_w2.data(), m_w2.size());
    readFloats(m_b2.data(), m_b2.size());
    readFloats(m_w3.data(), m_w3.size());
    readFloats(&m_b3, 1);
}

int NeuralEvaluator::evaluate(const Board& board) const{
    // finally, after many days it is completed
    std::array<float, 128> h1{};
    for (int i = 0; i < 128; i++){
        h1[i] = m_b1[i];
    }
    for (int rank = 0; rank < 8; rank++){
        for (int file = 0; file < 8; file++){
            Piece p = board.pieceAt(makeSquare(file, rank));
            if (p.isEmpty()) continue;
            int plane = (p.color == board.sideToMove() ? 0 : 6) + static_cast<int>(p.type) - 1;
            int mapRank = (board.sideToMove() == Color::White ? rank : 7 - rank);
            int idx = 64 * plane + 8 * mapRank + file;
            for (int i = 0; i < 128; i++){
                h1[i] += m_w1[idx * 128 + i];
            }
        }
    }
    for (int i = 0; i < 128; i++){
        h1[i] = std::clamp(h1[i], 0.0f, 1.0f);
    }
    std::array<float, 32> h2;
    for (int i = 0; i < 32; i++){
        h2[i] = m_b2[i];
    }
    for (int i = 0; i < 128; i++){
        if (h1[i] == 0.0f) continue;
        for (int j = 0; j < 32; j++){
            h2[j] += h1[i] * m_w2[i * 32 + j];
        }
    }
    for (int i = 0; i < 32; i++){
        h2[i] = std::clamp(h2[i], 0.0f, 1.0f);
    }
    float eval = m_b3;
    for (int i = 0; i < 32; i++){
        if (h2[i] == 0.0f) continue;
        eval += h2[i] * m_w3[i];
    }
    return static_cast<int>(std::round(eval * 400.0f));
}

