#pragma once
#include "Types.hpp"
#include "Board.hpp"

class MoveGen{
public:
    std::vector<Move> generatePsuedoLegalMoves(const Board& board);
    std::vector<Move> generateLegalMoves(Board& board);
};