#pragma once
#include "Board.hpp"
#include "MoveGen.hpp"
#include "Evaluator.hpp"
#include <cstdint>

struct SearchResult{
    Move bestMove;
    int score = 0;
    std::uint64_t nodes = 0;
};

class ISearcher{
public:
    virtual ~ISearcher() = default;
    virtual SearchResult search(Board& board, int depth, const IEvaluator& evaluator) = 0;
};

class MinimaxSearcher : public ISearcher{
private:
    int negamax(Board& board, int depth, int ply, const IEvaluator& evaluator, std::uint64_t& nodes);
public:
    SearchResult search(Board& board, int depth, const IEvaluator& evaluator) override ;
};

class AlphaBetaSearcher : public ISearcher{
private:
    int alphabeta(Board& board, int depth, int ply, int alpha, int beta, const IEvaluator& evaluator, std::uint64_t& nodes);
    int quiscence(Board& board, int alpha, int beta, const IEvaluator& evaluator, std::uint64_t& nodes);
public:
    SearchResult search(Board& board, int depth, const IEvaluator& evaluator) override ;
};