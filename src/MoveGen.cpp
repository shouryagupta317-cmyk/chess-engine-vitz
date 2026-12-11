#include "MoveGen.hpp"

std::vector<Move> MoveGen::generateLegalMoves(Board& board){
    std::vector<Move> moves;
    Color color = board.sideToMove();
    std::vector<Move> psuedoLegalMoves = generatePsuedoLegalMoves(board);
    for (Move move : psuedoLegalMoves){
        board.makeMove(move);
        if (!board.isInCheck(color)){
            moves.push_back(move);
        }
        board.undoMove();
    }
    return moves;
}

std::vector<Move> MoveGen::generatePsuedoLegalMoves(const Board& board){
    std::vector<Move> moves;
    Color color = board.sideToMove();
    for (int rank = 0; rank < 8; rank++){
        for (int file = 0; file < 8; file++){
            Square from = makeSquare(file, rank);
            Piece p = board.pieceAt(from);
            if (p.color != color || p.type == PieceType::None) continue;
            if (p.type == PieceType::Pawn){
                std::array<std::array<int, 2>, 3> pawnOffset;
                if (color == Color::White) pawnOffset = {{{0, 1}, {1, 1}, {-1, 1}}};
                else pawnOffset = {{{0, -1}, {1, -1}, {-1, -1}}};
                for (int i = 0; i < 3; i++){
                    int n_file = file + pawnOffset[i][0];
                    int n_rank = rank + pawnOffset[i][1];
                    if (n_file >= 0 && n_file < 8 && n_rank >= 0 && n_rank < 8){
                        Square to = makeSquare(n_file, n_rank);
                        Piece atk = board.pieceAt(to);
                        if (i == 0){
                            if (atk.type == PieceType::None){
                                if (rankOf(to) == 7 || rankOf(to) == 0){
                                    moves.push_back(Move{from, to, PieceType::Queen, false, false});
                                    moves.push_back(Move{from, to, PieceType::Knight, false, false});
                                    moves.push_back(Move{from, to, PieceType::Bishop, false, false});
                                    moves.push_back(Move{from, to, PieceType::Rook, false, false});
                                }
                                else{
                                    moves.push_back(Move{from, to, PieceType::None, false, false});
                                    int startRank = (color == Color::White) ? 1 : 6;
                                    if (rank == startRank){
                                        Square twoStep = makeSquare(file, rank + 2 * pawnOffset[0][1]);
                                        if (board.pieceAt(twoStep).type == PieceType::None){
                                            moves.push_back(Move{from, twoStep, PieceType::None, false, false});
                                        }
                                    }
                                }
                            }
                        }
                        else{
                            if (atk.type == PieceType::None){
                                if (to == board.enPassant()){
                                    moves.push_back(Move{from, to, PieceType::None, true, false});
                                }
                            }
                            else{
                                if (atk.color != color){
                                    if (rankOf(to) == 7 || rankOf(to) == 0){
                                        moves.push_back(Move{from, to, PieceType::Queen, false, false});
                                        moves.push_back(Move{from, to, PieceType::Knight, false, false});
                                        moves.push_back(Move{from, to, PieceType::Bishop, false, false});
                                        moves.push_back(Move{from, to, PieceType::Rook, false, false});
                                    }
                                    else moves.push_back(Move{from, to, PieceType::None, false, false});
                                }
                            }
                        }
                    }
                }
            }
            if (p.type == PieceType::Knight){
                std::array<std::array<int, 2>, 8> knightOffset = {{{1, 2}, {1, -2}, {-1, 2}, {-1, -2},
                                                     {2, 1}, {2, -1}, {-2, -1}, {-2, 1}}};
                for (int i = 0; i < 8; i++){
                    int n_file = file + knightOffset[i][0];
                    int n_rank = rank + knightOffset[i][1];
                    if (n_rank >= 0 && n_rank < 8 && n_file >= 0 && n_file < 8){
                        Square to = makeSquare(n_file, n_rank);
                        if (board.pieceAt(to).color != color){
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                        }
                    }
                }
            }
            if (p.type == PieceType::Bishop || p.type == PieceType::Queen){
                for (int offset = 1; offset < 8; offset++){
                    int n_file = file + offset;
                    int n_rank = rank + offset;
                    if (n_file >= 0 && n_file < 8 && n_rank >= 0 && n_rank < 8){
                        Square to = makeSquare(n_file, n_rank);
                        if (board.pieceAt(to).color == color) break;
                        else if (board.pieceAt(to).color == Color::None){
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                        }
                        else{
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                            break;
                        }
                    }
                }
                for (int offset = -1; offset > -8; offset--){
                    int n_file = file + offset;
                    int n_rank = rank + offset;
                    if (n_file >= 0 && n_file < 8 && n_rank >= 0 && n_rank < 8){
                        Square to = makeSquare(n_file, n_rank);
                        if (board.pieceAt(to).color == color) break;
                        else if (board.pieceAt(to).color == Color::None){
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                        }
                        else{
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                            break;
                        }
                    }
                }
                for (int offset = 1; offset < 8; offset++){
                    int n_file = file + offset;
                    int n_rank = rank - offset;
                    if (n_file >= 0 && n_file < 8 && n_rank >= 0 && n_rank < 8){
                        Square to = makeSquare(n_file, n_rank);
                        if (board.pieceAt(to).color == color) break;
                        else if (board.pieceAt(to).color == Color::None){
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                        }
                        else{
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                            break;
                        }
                    }
                }
                for (int offset = -1; offset > -8; offset--){
                    int n_file = file + offset;
                    int n_rank = rank - offset;
                    if (n_file >= 0 && n_file < 8 && n_rank >= 0 && n_rank < 8){
                        Square to = makeSquare(n_file, n_rank);
                        if (board.pieceAt(to).color == color) break;
                        else if (board.pieceAt(to).color == Color::None){
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                        }
                        else{
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                            break;
                        }
                    }
                }
            }
            if (p.type == PieceType::King){
                std::array<std::array<int, 2>, 8> kingOffset = {{{1, -1}, {-1, -1}, {1, 1}, {-1, 1}, {1, 0},
                                                    {0, 1}, {-1, 0}, {0, -1}}};
                for (int i = 0; i < 8; i++){
                    int n_file = file + kingOffset[i][0];
                    int n_rank = rank + kingOffset[i][1];
                    if (n_rank >= 0 && n_rank < 8 && n_file >= 0 && n_file < 8){
                        Square to = makeSquare(n_file, n_rank);
                        if (board.pieceAt(to).color != color){
                            moves.push_back(Move{from, to, PieceType::None, false, false});
                        }
                    }
                }
                if (!board.isInCheck(color)){
                    CastlingRights cr = board.castlingRights();
                    Color enemy = opposite(color);
                    if (color == Color::White && from == Square::e1){
                        if (cr.whiteKingSide &&
                            board.pieceAt(Square::f1).isEmpty() &&
                            board.pieceAt(Square::g1).isEmpty() &&
                            board.pieceAt(Square::h1) == Piece{PieceType::Rook, Color::White} &&
                            !board.isSquareAttacked(Square::f1, enemy) &&
                            !board.isSquareAttacked(Square::g1, enemy)){
                            moves.push_back(Move{Square::e1, Square::g1, PieceType::None, false, true});
                        }
                        if (cr.whiteQueenSide &&
                            board.pieceAt(Square::d1).isEmpty() &&
                            board.pieceAt(Square::c1).isEmpty() &&
                            board.pieceAt(Square::b1).isEmpty() &&
                            board.pieceAt(Square::a1) == Piece{PieceType::Rook, Color::White} &&
                            !board.isSquareAttacked(Square::d1, enemy) &&
                            !board.isSquareAttacked(Square::c1, enemy)){
                            moves.push_back(Move{Square::e1, Square::c1, PieceType::None, false, true});
                        }
                    }
                    else if (color == Color::Black && from == Square::e8){
                        if (cr.blackKingSide &&
                            board.pieceAt(Square::f8).isEmpty() &&
                            board.pieceAt(Square::g8).isEmpty() &&
                            board.pieceAt(Square::h8) == Piece{PieceType::Rook, Color::Black} &&
                            !board.isSquareAttacked(Square::f8, enemy) &&
                            !board.isSquareAttacked(Square::g8, enemy)){
                            moves.push_back(Move{Square::e8, Square::g8, PieceType::None, false, true});
                        }
                        if (cr.blackQueenSide &&
                            board.pieceAt(Square::d8).isEmpty() &&
                            board.pieceAt(Square::c8).isEmpty() &&
                            board.pieceAt(Square::b8).isEmpty() &&
                            board.pieceAt(Square::a8) == Piece{PieceType::Rook, Color::Black} &&
                            !board.isSquareAttacked(Square::d8, enemy) &&
                            !board.isSquareAttacked(Square::c8, enemy)){
                            moves.push_back(Move{Square::e8, Square::c8, PieceType::None, false, true});
                        }
                    }
                }
            }
            if (p.type == PieceType::Rook || p.type == PieceType::Queen){
                for (int n_file = file - 1; n_file >= 0; n_file--){
                    Square to = makeSquare(n_file, rank);
                    if (board.pieceAt(to).color == color) break;
                    else if (board.pieceAt(to).color == Color::None){
                        moves.push_back(Move{from, to, PieceType::None, false, false});
                    }
                    else{
                        moves.push_back(Move{from, to, PieceType::None, false, false});
                        break;
                    }
                }
                for (int n_file = file + 1; n_file < 8; n_file++){
                    Square to = makeSquare(n_file, rank);
                    if (board.pieceAt(to).color == color) break;
                    else if (board.pieceAt(to).color == Color::None){
                        moves.push_back(Move{from, to, PieceType::None, false, false});
                    }
                    else{
                        moves.push_back(Move{from, to, PieceType::None, false, false});
                        break;
                    }
                }
                for (int n_rank = rank + 1; n_rank < 8; n_rank++){
                    Square to = makeSquare(file, n_rank);
                    if (board.pieceAt(to).color == color) break;
                    else if (board.pieceAt(to).color == Color::None){
                        moves.push_back(Move{from, to, PieceType::None, false, false});
                    }
                    else{
                        moves.push_back(Move{from, to, PieceType::None, false, false});
                        break;
                    }
                }
                for (int n_rank = rank - 1; n_rank >= 0; n_rank--){
                    Square to = makeSquare(file, n_rank);
                    if (board.pieceAt(to).color == color) break;
                    else if (board.pieceAt(to).color == Color::None){
                        moves.push_back(Move{from, to, PieceType::None, false, false});
                    }
                    else{
                        moves.push_back(Move{from, to, PieceType::None, false, false});
                        break;
                    }
                }
            }
        }
    }
    return moves;
}