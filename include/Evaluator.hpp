#pragma once
#include "Board.hpp"
#include <vector>
#include <string>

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

class NeuralEvaluator : public IEvaluator{
private:
    std::vector<float> m_w1, m_b1, m_w2, m_b2, m_w3;
    float m_b3 = 0.0f;
public:
    NeuralEvaluator(const std::string& weightsPath);
    int evaluate(const Board& board) const override;
};