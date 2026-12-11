#include "Uci.hpp"

int main() {
    MaterialEvaluator evaluator;
    AlphaBetaSearcher searcher;
    Uci uci(searcher, evaluator);
    uci.loop();
    return 0;
}