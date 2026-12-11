#include "Searcher.hpp"
#include <algorithm>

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
    if (depth <= 0){
        return evaluator.evaluate(board);
    }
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