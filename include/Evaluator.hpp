#pragma once
#include "Board.hpp"

class IEvaluator{
public:
    virtual ~IEvaluator() = default;
    virtual int evaluate(const Board& board) const = 0;
};

class MaterialEvaluator : public IEvaluator{
public:
    int evaluate(const Board& board) const override;
};

class PsqtEvaluator : public IEvaluator{
public:
    int evaluate(const Board& board) const override;
};