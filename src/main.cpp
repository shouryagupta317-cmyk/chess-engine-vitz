#include "Uci.hpp"

int main() {
    PsqtEvaluator evaluator;
    AlphaBetaSearcher searcher;
    Uci uci(searcher, evaluator);
    uci.loop();
    return 0;
}