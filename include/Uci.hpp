#pragma once
#include "Searcher.hpp"
#include <string>
#include <sstream>

class Uci{
private:
    Board m_board;
    ISearcher& m_searcher;
    const IEvaluator& m_evaluator;
    void handlePosition(std::istringstream& iss);
    void handleGo(std::istringstream& iss);
    Move ParseUciMove(const std::string& str);
public:
    Uci(ISearcher& searcher, const IEvaluator& evaluator);
    void loop();
};