#include "Board.hpp"
#include <iostream>

int main(){
    Board b;
    b.loadFromFEN(b.START_FEN);
    b.print();
    return 0;
}