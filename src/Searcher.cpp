#include "Searcher.hpp"
#include <algorithm>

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
    int scoreMove(const Board& board, const Move& move){
        int score = 0;
        if (!board.pieceAt(move.to).isEmpty() || move.isEnPassant){
            int captured = move.isEnPassant ? 100 : pieceValue(board.pieceAt(move.to).type);
            int attacker = pieceValue(board.pieceAt(move.from).type);
            score += 10000 + 10 * captured - attacker;
        }
        if (move.promotion != PieceType::None){
            score += 8000 + pieceValue(move.promotion);
        }
        return score;
    }
}

constexpr int INF = 1000000000;
constexpr int MATE_SCORE = 100000;

int MinimaxSearcher::negamax(Board& board, int depth, int ply, const IEvaluator& evaluator, std::uint64_t& nodes){
    nodes++;
    MoveGen gen;
    auto moves = gen.generateLegalMoves(board);
    if (moves.empty()){
        if (board.isInCheck(board.sideToMove())){
            return -MATE_SCORE + ply;
        }
        return 0;
    }
    if (depth <= 0){
        return evaluator.evaluate(board);
    }
    int score = -INF;
    for (const Move& move : moves){
        board.makeMove(move);
        score = std::max(score, -negamax(board, depth - 1, ply + 1, evaluator, nodes));
        board.undoMove();
    }
    return score;
}

SearchResult MinimaxSearcher::search(Board& board, int depth, const IEvaluator& evaluator){
    MoveGen gen;
    auto moves = gen.generateLegalMoves(board);
    if (moves.empty()){
        if (board.isInCheck(board.sideToMove())){
            return SearchResult{Move{}, -MATE_SCORE, 0};
        }
        return SearchResult{Move{}, 0, 0};
    }
    SearchResult result{};
    result.score = -INF;
    for (Move move : moves){
        board.makeMove(move);
        int curr_score = -negamax(board, depth - 1, 1, evaluator, result.nodes);
        if (curr_score > result.score){
            result.score = curr_score;
            result.bestMove = move;
        }
        board.undoMove();
    }
    return result;
}

int AlphaBetaSearcher::quiscence(Board& board, int alpha, int beta, const IEvaluator& evaluator, std::uint64_t& nodes){
    nodes++;
    MoveGen gen;
    auto moves = gen.generateLegalMoves(board);
    if (moves.empty()){
        if (board.isInCheck(board.sideToMove())){
            return -MATE_SCORE;
        }
        else return 0;
    }
    int stopCap = evaluator.evaluate(board);
    if (stopCap >= beta) return beta;
    if (stopCap >= alpha) alpha = stopCap;
    sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b){
        return scoreMove(board, a) > scoreMove(board, b);
    });
    for (Move move : moves){
        if (scoreMove(board, move) == 0) break;
        board.makeMove(move);
        int newScore = -quiscence(board, -beta, -alpha, evaluator, nodes);
        board.undoMove();
        if (newScore >= beta) return beta;
        if (newScore > alpha) alpha = newScore;
    }
    return alpha;
}

int AlphaBetaSearcher::alphabeta(Board& board, int depth, int ply, int alpha, int beta, const IEvaluator& evaluator, std::uint64_t& nodes){
    nodes++;
    MoveGen gen;
    auto moves = gen.generateLegalMoves(board);
    if (moves.empty()){
        if (board.isInCheck(board.sideToMove())){
            return -MATE_SCORE + ply;
        }
        return 0;
    }
    if (board.isRepetition() || board.halfmoveClock() >= 100){
        return 0;
    }
    if (depth <= 0){
        return quiscence(board, alpha, beta, evaluator, nodes);
    }
    std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b){
        return scoreMove(board, a) > scoreMove(board, b);
    });
    int score = -INF;
    for (const Move& move : moves){
        board.makeMove(move);
        score = std::max(score, -alphabeta(board, depth - 1, ply + 1, -beta, -alpha, evaluator, nodes));
        board.undoMove();
        alpha = std::max(score, alpha);
        if (alpha >= beta){
            break;
        }
    }
    return score;
}

SearchResult AlphaBetaSearcher::search(Board& board, int depth, const IEvaluator& evaluator){
    MoveGen gen;
    auto moves = gen.generateLegalMoves(board);
    std::sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b){
        return scoreMove(board, a) > scoreMove(board, b);
    });
    if (moves.empty()){
        if (board.isInCheck(board.sideToMove())){
            return SearchResult{Move{}, -MATE_SCORE, 0};
        }
        return SearchResult{Move{}, 0, 0};
    }
    SearchResult result{};
    result.score = -INF;
    int alpha = -INF;
    int beta = INF;
    for (Move move : moves){
        board.makeMove(move);
        int curr_score = -alphabeta(board, depth - 1, 1, -beta, -alpha, evaluator, result.nodes);
        alpha = std::max(alpha, curr_score);
        if (curr_score > result.score){
            result.score = curr_score;
            result.bestMove = move;
        }
        board.undoMove();
    }
    return result;
}