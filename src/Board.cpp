#include "Board.hpp"
#include <sstream>
#include <cctype>
#include <iostream>
#include <cstdlib>
#include <random>
#include <algorithm>

namespace{
    struct zKeys{
        std::uint64_t posKeys[2][6][64];
        std::uint64_t sideKey = 0;
        std::uint64_t castlingKeys[4];
        std::uint64_t enpKeys[8];
        zKeys(){
            std::mt19937_64 rng(67);
            for (int i = 0; i < 2; i++){
                for (int j = 0; j < 6; j++){
                    for (int k = 0; k < 64; k++){
                        posKeys[i][j][k] = rng();
                    }
                }
            }
            sideKey = rng();
            for (int i = 0; i < 4; i++){
                castlingKeys[i] = rng();
            }
            for (int i = 0; i < 8; i++){
                enpKeys[i] = rng();
            }
        }

    };
    static zKeys zkeys = zKeys();
    std::uint64_t zHash(const Board& board){
        std::uint64_t hash = 0;
        for (int i = 0; i < 64; i++){
            Square sq = static_cast<Square>(i);
            Piece p = board.pieceAt(sq);
            if (p.type == PieceType::None) continue;
            else{
                hash ^= zkeys.posKeys[static_cast<int>(p.color)][static_cast<int>(p.type) - 1][i];
            }
        }
        if (board.sideToMove() == Color::Black) hash ^= zkeys.sideKey;
        if (board.castlingRights().whiteKingSide) hash ^= zkeys.castlingKeys[0];
        if (board.castlingRights().whiteQueenSide) hash ^= zkeys.castlingKeys[1];
        if (board.castlingRights().blackKingSide) hash ^= zkeys.castlingKeys[2];
        if (board.castlingRights().blackQueenSide) hash ^= zkeys.castlingKeys[3];
        if (board.enPassant() != Square::None){
            int file = fileOf(board.enPassant());
            hash ^= zkeys.enpKeys[file];
        }
        return hash;
    }
}

char pieceToChar(Piece p){
    if (p.isEmpty()) return '.';
    char c = '.';
    switch (p.type){
        case PieceType::Pawn:   c = 'p'; break;
        case PieceType::Knight: c = 'n'; break;
        case PieceType::Bishop: c = 'b'; break;
        case PieceType::Rook:   c = 'r'; break;
        case PieceType::Queen:  c = 'q'; break;
        case PieceType::King:   c = 'k'; break;
        default: return '.';
    }
    if (p.color == Color::White){
        c = static_cast<char>(std::toupper(static_cast<char>(c)));
    }
    return c;
}

Piece charToPiece(char c){
    Color color = std::isupper(static_cast<char>(c)) ? Color::White : Color::Black;
    char lower = static_cast<char>(std::tolower(static_cast<char>(c)));
    switch (lower){
        case 'p': return Piece(PieceType::Pawn,   color);
        case 'n': return Piece(PieceType::Knight, color);
        case 'b': return Piece(PieceType::Bishop, color);
        case 'r': return Piece(PieceType::Rook,   color);
        case 'q': return Piece(PieceType::Queen,  color);
        case 'k': return Piece(PieceType::King,   color);
        default:  return Piece{};
    }
}

Board::Board(const std::string& fen){
    Board::loadFromFEN(fen);
}

void Board::clear(){
    m_Squares.fill(Piece{});
    m_sideToMove = Color::White;
    m_castling = CastlingRights{};
    m_enPassant = Square::None;
    m_halfMoveClock = 0;
    m_fullMoveClock = 1;
    m_history.clear();
    m_hash = 0;
}

bool Board::loadFromFEN(const std::string& fen){
    Board::clear();
    std::vector<std::string> data;
    std::string word;
    std::istringstream iss(fen);
    while (iss >> word){
        data.push_back(word);
    }
    // data[0] = position, data[1] = move color, data[2] = castling info, data[3] = enpassant
    // data[4] = halfmoves, data[5] = fullmoves
    if (data.size() != 6) {clear(); return false;}
    int j = 0;
    for (int rank = 7; rank >= 0; rank--){
        int file = 0;
        while (j < static_cast<int>(data[0].size())){
            int curr = data[0][j];
            if (curr == '/'){j++; break;}
            if (curr >= '1' && curr <= '8'){
                int num = static_cast<int>(curr - '0');
                if (file + num > 8){clear(); return false;}
                for (int i = 0; i < num; i++){
                    int sq = 8 * rank + file;
                    m_Squares[sq] = Piece{};
                    file++;
                }
            }
            else{
                if (file >= 8) {clear(); return false;}
                Piece p = charToPiece(curr);
                if (p.isEmpty()){clear(); return false;}
                m_Squares[8 * rank + file] = p;
                file++;
            }
            j++;
        }
        if (file != 8){clear(); return false;}
    }
    if (data[1] != "w" && data[1] != "b"){clear(); return false;}
    m_sideToMove = (data[1] == "w" ? Color::White : Color::Black);
    m_castling = CastlingRights{};
    for (char c : data[2]){
        if (c == 'K') m_castling.whiteKingSide = true;
        if (c == 'k') m_castling.blackKingSide = true;
        if (c == 'Q') m_castling.whiteQueenSide = true;
        if (c == 'q') m_castling.blackQueenSide = true;
    }
    m_enPassant = stringToSquare(data[3]);
    m_halfMoveClock = std::stoi(data[4]);
    m_fullMoveClock = std::stoi(data[5]);
    m_hash = zHash(*this);
    return true;
}

void Board::print() const {
    std::cout << "+";
    for (int i = 0; i < 17; i++) std::cout << "-";
    std::cout << "+\n";
    for (int rank = 7; rank >= 0; rank--){
        std::cout << "| ";
        for (int file = 0; file < 8; file++){
            Piece piece = m_Squares[8 * rank + file];
            std::cout << pieceToChar(piece) << " ";
        }
        std::cout << "|\n";
    }
    std::cout << "+";
    for (int i = 0; i < 17; i++) std::cout << "-";
    std::cout << "+\n";
}

std::string Board::ToFEN() const {
    std::string fen;
    std::array<std::string, 6> data;
    for (int rank = 7; rank >= 0; rank--){
        int countBlank = 0;
        for (int file = 0; file < 8; file++){
            int sq = 8 * rank + file;
            char c = pieceToChar(m_Squares[sq]);
            if (c == '.') countBlank++;
            else{
                if (countBlank != 0){
                    data[0] += std::to_string(countBlank);
                }
                data[0] += c;
                countBlank = 0;
            }
        }
        if (countBlank != 0){
            data[0] += std::to_string(countBlank);
        }
        if (rank > 0) data[0] += "/";
    }
    data[1] = (m_sideToMove == Color::White ? "w" : "b");
    if (m_castling == CastlingRights{}) data[2] = "-";
    if (m_castling.whiteKingSide) data[2] += "K";
    if (m_castling.whiteQueenSide) data[2] += "Q";
    if (m_castling.blackKingSide) data[2] += "k";
    if (m_castling.blackQueenSide) data[2] += "q";
    data[3] = squareToString(m_enPassant);
    data[4] = std::to_string(m_halfMoveClock);
    data[5] = std::to_string(m_fullMoveClock);
    for (int i = 0; i < 6; i++){
        fen += data[i];
        if (i < 5) fen += " ";
    }
    return fen;
}

Piece Board::pieceAt(Square square) const {
    if (square == Square::None) return Piece{};
    return m_Squares[static_cast<int>(square)];
}

Color Board::sideToMove() const {
    return m_sideToMove;
}

Square Board::enPassant() const {
    return m_enPassant;
}

int Board::halfmoveClock() const {
    return m_halfMoveClock;
}

int Board::fullmoveClock() const {
    return m_fullMoveClock;
}

CastlingRights Board::castlingRights() const {
    return m_castling;
}

void Board::makeMove(const Move& move){
    UndoInfo undoinfo{};
    undoinfo.move = move;
    undoinfo.prevHash = m_hash;
    if (!move.isEnPassant){
        if (move.to != Square::None){
            undoinfo.capturedPiece = pieceAt(move.to);
            if (!undoinfo.capturedPiece.isEmpty()){
                m_hash ^= zkeys.posKeys[static_cast<int>(opposite(m_sideToMove))][static_cast<int>(undoinfo.capturedPiece.type) - 1][static_cast<int>(move.to)];
            }
        }
    }
    else{
        Square captureSquare = makeSquare(fileOf(move.to), rankOf(move.from));
        undoinfo.capturedPiece = pieceAt(captureSquare);
        m_hash ^= zkeys.posKeys[static_cast<int>(opposite(m_sideToMove))][static_cast<int>(PieceType::Pawn) - 1][static_cast<int>(captureSquare)];
    }
    undoinfo.prevCastling = m_castling;
    undoinfo.prevEnPassant = m_enPassant;
    undoinfo.prevHalfmoveClock = m_halfMoveClock;
    m_history.push_back(undoinfo);
    Piece moving = pieceAt(move.from);
    m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(moving.type) - 1][static_cast<int>(move.from)];
    m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(moving.type) - 1][static_cast<int>(move.to)];
    m_Squares[static_cast<int>(move.from)] = Piece{};
    m_Squares[static_cast<int>(move.to)] = moving;
    if (move.promotion != PieceType::None){
        m_Squares[static_cast<int>(move.to)].type = move.promotion;
        m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(moving.type) - 1][static_cast<int>(move.to)];
        m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(move.promotion) - 1][static_cast<int>(move.to)];
    }
    if (move.isEnPassant){
        m_Squares[static_cast<int>(makeSquare(fileOf(move.to), rankOf(move.from)))] = Piece{};
    }
    if (move.isCastling){
        if (move.to == Square::g1){
            Piece movingRook = pieceAt(Square::h1);
            m_Squares[static_cast<int>(Square::h1)] = Piece{};
            m_Squares[static_cast<int>(Square::f1)] = movingRook;
            m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(PieceType::Rook) - 1][static_cast<int>(Square::h1)];
            m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(PieceType::Rook) - 1][static_cast<int>(Square::f1)];
        }
        else if (move.to == Square::c1){
            Piece movingRook = pieceAt(Square::a1);
            m_Squares[static_cast<int>(Square::a1)] = Piece{};
            m_Squares[static_cast<int>(Square::d1)] = movingRook;
            m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(PieceType::Rook) - 1][static_cast<int>(Square::a1)];
            m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(PieceType::Rook) - 1][static_cast<int>(Square::d1)];
        }
        else if (move.to == Square::g8){
            Piece movingRook = pieceAt(Square::h8);
            m_Squares[static_cast<int>(Square::h8)] = Piece{};
            m_Squares[static_cast<int>(Square::f8)] = movingRook;
            m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(PieceType::Rook) - 1][static_cast<int>(Square::h8)];
            m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(PieceType::Rook) - 1][static_cast<int>(Square::f8)];
        }
        else{
            Piece movingRook = pieceAt(Square::a8);
            m_Squares[static_cast<int>(Square::a8)] = Piece{};
            m_Squares[static_cast<int>(Square::d8)] = movingRook;
            m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(PieceType::Rook) - 1][static_cast<int>(Square::a8)];
            m_hash ^= zkeys.posKeys[static_cast<int>(m_sideToMove)][static_cast<int>(PieceType::Rook) - 1][static_cast<int>(Square::d8)];
        }
    }
    if (m_enPassant != Square::None) m_hash ^= zkeys.enpKeys[fileOf(m_enPassant)];
    m_enPassant = Square::None;
    if (moving.type == PieceType::Pawn && std::abs(rankOf(move.from) - rankOf(move.to)) == 2){
        m_enPassant = makeSquare(fileOf(move.from), (rankOf(move.from) + rankOf(move.to)) / 2);
        m_hash ^= zkeys.enpKeys[fileOf(m_enPassant)];
    }
    if (undoinfo.capturedPiece != Piece{} || moving.type == PieceType::Pawn){
        m_halfMoveClock = 0;
    }
    else m_halfMoveClock++;
    if (m_sideToMove == Color::Black){
        m_fullMoveClock++;
    }
    if (m_castling.whiteKingSide) m_hash ^= zkeys.castlingKeys[0];
    if (m_castling.whiteQueenSide) m_hash ^= zkeys.castlingKeys[1];
    if (m_castling.blackKingSide) m_hash ^= zkeys.castlingKeys[2];
    if (m_castling.blackQueenSide) m_hash ^= zkeys.castlingKeys[3];
    if (moving.type == PieceType::King){
        if (m_sideToMove == Color::White){
            m_castling.whiteKingSide = false;
            m_castling.whiteQueenSide = false;
        }
        else{
            m_castling.blackKingSide = false;
            m_castling.blackQueenSide = false;
        }
    }
    if (move.from == Square::h1 || move.to == Square::h1){
        m_castling.whiteKingSide = false;
    }
    if (move.from == Square::a1 || move.to == Square::a1){
        m_castling.whiteQueenSide = false;
    }
    if (move.from == Square::h8 || move.to == Square::h8){
        m_castling.blackKingSide = false;
    }
    if (move.from == Square::a8 || move.to == Square::a8){
        m_castling.blackQueenSide = false;
    }
    if (m_castling.whiteKingSide) m_hash ^= zkeys.castlingKeys[0];
    if (m_castling.whiteQueenSide) m_hash ^= zkeys.castlingKeys[1];
    if (m_castling.blackKingSide) m_hash ^= zkeys.castlingKeys[2];
    if (m_castling.blackQueenSide) m_hash ^= zkeys.castlingKeys[3];
    m_hash ^= zkeys.sideKey;
    m_sideToMove = opposite(m_sideToMove);
}

void Board::undoMove(){
    UndoInfo undoinfo = m_history.back();
    Move move = undoinfo.move;
    m_history.pop_back();
    m_sideToMove = opposite(m_sideToMove);
    if (m_sideToMove == Color::Black) m_fullMoveClock--;
    m_halfMoveClock = undoinfo.prevHalfmoveClock;
    m_enPassant = undoinfo.prevEnPassant;
    m_castling = undoinfo.prevCastling;
    m_hash = undoinfo.prevHash;
    Piece moving = pieceAt(move.to);
    m_Squares[static_cast<int>(move.to)] = Piece{};
    m_Squares[static_cast<int>(move.from)] = moving;
    if (move.promotion != PieceType::None){
        m_Squares[static_cast<int>(move.from)] = Piece{PieceType::Pawn, m_sideToMove};
    }
    if (move.isEnPassant){
        m_Squares[static_cast<int>(makeSquare(fileOf(move.to), rankOf(move.from)))] = Piece{PieceType::Pawn, opposite(m_sideToMove)};
    }
    else{
        m_Squares[static_cast<int>(move.to)] = undoinfo.capturedPiece;
    }
    if (move.isCastling){
        if (move.to == Square::g1){
            Piece movingRook = pieceAt(Square::f1);
            m_Squares[static_cast<int>(Square::f1)] = Piece{};
            m_Squares[static_cast<int>(Square::h1)] = movingRook;
        }
        else if (move.to == Square::c1){
            Piece movingRook = pieceAt(Square::d1);
            m_Squares[static_cast<int>(Square::d1)] = Piece{};
            m_Squares[static_cast<int>(Square::a1)] = movingRook;
        }
        else if (move.to == Square::g8){
            Piece movingRook = pieceAt(Square::f8);
            m_Squares[static_cast<int>(Square::f8)] = Piece{};
            m_Squares[static_cast<int>(Square::h8)] = movingRook;
        }
        else{
            Piece movingRook = pieceAt(Square::d8);
            m_Squares[static_cast<int>(Square::d8)] = Piece{};
            m_Squares[static_cast<int>(Square::a8)] = movingRook;
        }
    }
}

bool Board::isSquareAttacked(Square sq, Color byColor) const {
    int rank = rankOf(sq);
    int file = fileOf(sq);
    // knight attack
    std::array<std::array<int, 2>, 8> knightOffset = {{{1, 2}, {1, -2}, {-1, 2}, {-1, -2},
                                                     {2, 1}, {2, -1}, {-2, -1}, {-2, 1}}};
    for (int i = 0; i < 8; i++){
        int n_file = file + knightOffset[i][0];
        int n_rank = rank + knightOffset[i][1];
        if (n_rank >= 0 && n_rank < 8 && n_file >= 0 && n_file < 8 &&
            pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Knight, byColor}) return true;
    }
    // pawn attack
    std::array<std::array<int, 2>, 4> pawnOffset = {{{1, -1}, {-1, -1}, {1, 1}, {-1, 1}}};
    for (int i = 0; i < 4; i++){
        int n_file = file + pawnOffset[i][0];
        int n_rank = rank + pawnOffset[i][1];
        if (byColor == Color::White && n_rank > rank) continue;
        if (byColor == Color::Black && n_rank < rank) continue;
        if (n_rank >= 0 && n_rank < 8 && n_file >= 0 && n_file < 8){
            if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Pawn, byColor}) return true;
        }
    }
    // king attack
    std::array<std::array<int, 2>, 8> kingOffset = {{{1, -1}, {-1, -1}, {1, 1}, {-1, 1}, {1, 0},
                                                    {0, 1}, {-1, 0}, {0, -1}}};
    for (int i = 0; i < 8; i++){
        int n_file = file + kingOffset[i][0];
        int n_rank = rank + kingOffset[i][1];
        if (n_rank >= 0 && n_rank < 8 && n_file >= 0 && n_file < 8){
            if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::King, byColor}) return true;
        }
    }
    // rook attack + queen on horizontal or vertical attack
    for (int n_file = file - 1; n_file >= 0; n_file--){
        if (pieceAt(makeSquare(n_file, rank)) == Piece{}) continue;
        else if (pieceAt(makeSquare(n_file, rank)) == Piece{PieceType::Rook, byColor}) return true;
        else if (pieceAt(makeSquare(n_file, rank)) == Piece{PieceType::Queen, byColor}) return true;
        else break;
    }
    for (int n_file = file + 1; n_file < 8; n_file++){
        if (pieceAt(makeSquare(n_file, rank)) == Piece{}) continue;
        else if (pieceAt(makeSquare(n_file, rank)) == Piece{PieceType::Rook, byColor}) return true;
        else if (pieceAt(makeSquare(n_file, rank)) == Piece{PieceType::Queen, byColor}) return true;
        else break;
    }
    for (int n_rank = rank + 1; n_rank < 8; n_rank++){
        if (pieceAt(makeSquare(file, n_rank)) == Piece{}) continue;
        else if (pieceAt(makeSquare(file, n_rank)) == Piece{PieceType::Rook, byColor}) return true;
        else if (pieceAt(makeSquare(file, n_rank)) == Piece{PieceType::Queen, byColor}) return true;
        else break;
    }
    for (int n_rank = rank - 1; n_rank >= 0; n_rank--){
        if (pieceAt(makeSquare(file, n_rank)) == Piece{}) continue;
        else if (pieceAt(makeSquare(file, n_rank)) == Piece{PieceType::Rook, byColor}) return true;
        else if (pieceAt(makeSquare(file, n_rank)) == Piece{PieceType::Queen, byColor}) return true;
        else break;
    }
    // diagonal attack by bishop or queen
    for (int offset = 1; offset < 8; offset++){
        int n_file = file + offset;
        int n_rank = rank + offset;
        if (n_file >= 0 && n_file < 8 && n_rank >= 0 && n_rank < 8){
            if (pieceAt(makeSquare(n_file, n_rank)) == Piece{}) continue;
            else if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Bishop, byColor}) return true;
            else if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Queen, byColor}) return true;
            else break;
        }
    }
    for (int offset = -1; offset > -8; offset--){
        int n_file = file + offset;
        int n_rank = rank + offset;
        if (n_file >= 0 && n_file < 8 && n_rank >= 0 && n_rank < 8){
            if (pieceAt(makeSquare(n_file, n_rank)) == Piece{}) continue;
            else if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Bishop, byColor}) return true;
            else if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Queen, byColor}) return true;
            else break;
        }
    }
    for (int offset = 1; offset < 8; offset++){
        int n_file = file + offset;
        int n_rank = rank - offset;
        if (n_file >= 0 && n_file < 8 && n_rank >= 0 && n_rank < 8){
            if (pieceAt(makeSquare(n_file, n_rank)) == Piece{}) continue;
            else if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Bishop, byColor}) return true;
            else if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Queen, byColor}) return true;
            else break;
        }
    }
    for (int offset = -1; offset > -8; offset--){
        int n_file = file + offset;
        int n_rank = rank - offset;
        if (n_file >= 0 && n_file < 8 && n_rank >= 0 && n_rank < 8){
            if (pieceAt(makeSquare(n_file, n_rank)) == Piece{}) continue;
            else if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Bishop, byColor}) return true;
            else if (pieceAt(makeSquare(n_file, n_rank)) == Piece{PieceType::Queen, byColor}) return true;
            else break;
        }
    }
    return false;
}

bool Board::isInCheck(Color c) const {
    for (int rank = 0; rank < 8; rank++){
        for (int file = 0; file < 8; file++){
            Square sq = makeSquare(file, rank);
            if (pieceAt(sq) == Piece{PieceType::King, c}){
                return isSquareAttacked(sq, opposite(c));
            }
        }
    }
    return false;
}

std::uint64_t Board::hash() const {
    return m_hash;
}

bool Board::isRepetition(){
    int toCheck = std::min(static_cast<int>(m_history.size()), m_halfMoveClock);
    int sz = m_history.size();
    for (int i = 2; i <= toCheck; i++){
        if (m_history[sz - i].prevHash == m_hash){
            return true;
        }
    }
    return false;
}