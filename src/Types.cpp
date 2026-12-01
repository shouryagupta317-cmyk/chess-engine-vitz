#include "Types.hpp"

Piece::Piece(PieceType ctype, Color ccolor) : type(ctype), color(ccolor){}

bool Piece::isEmpty() const{
    if (color == Color::None) return true;
    return false;
}

int fileOf(Square sq){
    return static_cast<int>(sq) % 8;
}

int rankOf(Square sq){
    return static_cast<int>(sq) / 8;
}

Square makeSquare(int file, int rank){
    return static_cast<Square>(8 * rank + file);
}

std::string squareToString(Square sq){
    if (static_cast<int>(sq) >= 64) return "-";
    int f = fileOf(sq);
    int r = rankOf(sq);
    char rank = static_cast<char>('1' + r);
    char file = static_cast<char>('a' + f);
    return std::string{file, rank};
}

Square stringToSquare(std::string_view s){
    if (s.size() != 2) return Square::None;
    if (s[0] < 'a' || s[0] > 'h' || s[1] < '1' || s[1] > '8'){
        return Square::None;
    }
    int file = static_cast<int>(s[0] - 'a');
    int rank = static_cast<int>(s[1] - '1');
    return makeSquare(file, rank);
}

bool Move::isNull() const {
    if (Move::from == Square::None || Move::to == Square::None) return true;
    return false;
}

std::string Move::toUciString() const {
    if (Move::isNull()) return "0000";
    std::string result = squareToString(from) + squareToString(to);
    if (Move::promotion != PieceType::None){
        switch(Move::promotion){
            case PieceType::Queen:
                result += "q";
                break;
            case PieceType::Bishop:
                result += "b";
                break;
            case PieceType::Knight:
                result += "n";
                break;
            case PieceType::Rook:
                result += "r";
                break;
            default:
                break;
        }
    }
    return result;
}