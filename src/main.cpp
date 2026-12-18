#include "Uci.hpp"

int main() {
    NeuralEvaluator evaluator(R"(C:\Users\ASUS\Desktop\Engine C++\training\weights.bin)");
    AlphaBetaSearcher searcher;
    Uci uci(searcher, evaluator);
    uci.loop();
    return 0;
}