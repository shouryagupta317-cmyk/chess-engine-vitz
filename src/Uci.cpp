#include "Uci.hpp"
#include <iostream>
#include <string>

Uci::Uci(ISearcher& searcher, const IEvaluator& evaluator) : m_searcher{searcher}, m_evaluator{evaluator}{}

Move Uci::ParseUciMove(const std::string& str){
    MoveGen gen;
    auto moves = gen.generateLegalMoves(m_board);
    for (Move move : moves){
        std::string uciMove = move.toUciString();
        if (uciMove == str){
            return move;
        }
    }
    return Move{};
}


void Uci::loop(){
    std::string line;
    while (std::getline(std::cin, line)){
        std::istringstream iss(line);
        std::string word;
        std::vector<std::string> data;
        while (iss >> word){
            data.push_back(word);
        }
        if (data.empty()) continue;
        if (data[0] == "quit") break;
        if (data[0] == "uci"){
            std::cout << "id name MyEngine\n";
            std::cout << "id author Shourya\n";
            std::cout << "uciok" << std::endl;
        }
        else if (data[0] == "isready"){
            std::cout << "readyok" << std::endl;
        }
        else if (data[0] == "ucinewgame"){
            m_board.loadFromFEN(Board::START_FEN);
        }
        else if (data[0] == "position"){
            int i = 2;
            if (data[1] == "startpos"){
                m_board.loadFromFEN(Board::START_FEN);
            }
            else if (data[1] == "fen"){
                std::string fen;
                for (; i < static_cast<int>(data.size()); i++){
                    if (data[i] == "moves") break;
                    fen += data[i] + " ";
                }
                fen.pop_back();
                m_board.loadFromFEN(fen);
            }
            if (i < static_cast<int>(data.size()) && data[i] == "moves"){
                i++;
                while (i < static_cast<int>(data.size())){
                    Move move = ParseUciMove(data[i]);
                    if (!move.isNull()) m_board.makeMove(move);
                    i++;
                }
            }
        }
        else if (data[0] == "go"){
            int depth = 5;
            int i;
            for (i = 1; i + 1 < static_cast<int>(data.size()); i++){
                if (data[i] == "depth"){
                    depth = std::stoi(data[i + 1]);
                    break;
                }
            }
            SearchResult result = m_searcher.search(m_board, depth, m_evaluator);
            std::cout << "bestmove " << result.bestMove.toUciString() << std::endl;
        }
    }
}