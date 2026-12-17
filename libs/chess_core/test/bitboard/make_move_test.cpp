/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include <catch2/catch_all.hpp>

#include "chess_core/bitboard.h"
#include "chess_core/fen.h"
#include "chess_core/move.h"

using namespace chess_core;

TEST_CASE("Core.Bitboard.Bitboard.MakeMove.General", "[Bitboard][MakeMove]") {
    Bitboard board{FenString::starting_position()};

    Move m1 = Move::pawn_double_step(Square::E2, Square::E4);
    board.make_move(m1);

    CHECK(board.get_piece(Square::E2) == Piece::None);
    CHECK(board.get_piece(Square::E4) == Piece::WhitePawn);

    Move m2 = Move::pawn_double_step(Square::D7, Square::D5);
    board.make_move(m2);
    CHECK(board.get_piece(Square::D7) == Piece::None);
    CHECK(board.get_piece(Square::D5) == Piece::BlackPawn);

    Move m3 = Move::general_move(Square::F1, Square::C4);
    board.make_move(m3);
    CHECK(board.get_piece(Square::F1) == Piece::None);
    CHECK(board.get_piece(Square::C4) == Piece::WhiteBishop);

    Move m4 = Move::general_move(Square::E8, Square::D7);
    board.make_move(m4);
    CHECK(board.get_piece(Square::E8) == Piece::None);
    CHECK(board.get_piece(Square::D7) == Piece::BlackKing);

    Move m5 = Move::general_move(Square::G1, Square::F3);
    board.make_move(m5);
    CHECK(board.get_piece(Square::G1) == Piece::None);
    CHECK(board.get_piece(Square::F3) == Piece::WhiteKnight);

    Move m6 = Move::general_move(Square::D5, Square::C4, true);
    board.make_move(m6);
    CHECK(board.get_piece(Square::D5) == Piece::None);
    CHECK(board.get_piece(Square::C4) == Piece::BlackPawn);

    Move m7 = Move::castling_move(Square::E1, Square::G1, CastlingDirection::KingsideCastling);
    board.make_move(m7);
    CHECK(board.get_piece(Square::E1) == Piece::None);
    CHECK(board.get_piece(Square::G1) == Piece::WhiteKing);
    CHECK(board.get_piece(Square::H1) == Piece::None);
    CHECK(board.get_piece(Square::F1) == Piece::WhiteRook);
}

TEST_CASE("Core.Bitboard.Bitboard.MakeMove.Promotion", "[Bitboard][MakeMove]") {
    Bitboard board{FenString{"2kr4/p4P1p/1p6/8/2B3b1/2N2N2/PP1P2PP/2B1K3 w - - 0 1"}};

    Move m = Move::promotion_move(Square::F7, Square::F8, PieceType::Queen);
    board.make_move(m);
    CHECK(board.get_piece(Square::F7) == Piece::None);
    CHECK(board.get_piece(Square::F8) == Piece::WhiteQueen);
}

TEST_CASE("Core.Bitboard.Bitboard.MakeMove.Castling", "[Bitboard][MakeMove]") {
    FenString fen{"r3k2r/ppp2ppp/8/8/8/8/PPP2PPP/R3K2R w KQkq - 0 1"};
    Bitboard board1{fen};
    Bitboard board2{fen};
    Bitboard board3{fen};
    Bitboard board4{fen};

    Move white_kingside_castling = Move::castling_move(Square::E1, Square::G1, CastlingDirection::KingsideCastling);
    Move white_queenside_castling = Move::castling_move(Square::E1, Square::C1, CastlingDirection::QueensideCastling);
    Move black_kingside_castling = Move::castling_move(Square::E8, Square::G8, CastlingDirection::KingsideCastling);
    Move black_queenside_castling = Move::castling_move(Square::E8, Square::C8, CastlingDirection::QueensideCastling);

    board1.make_move(white_kingside_castling);
    CHECK(board1.get_piece(Square::E1) == Piece::None);
    CHECK(board1.get_piece(Square::G1) == Piece::WhiteKing);
    CHECK(board1.get_piece(Square::H1) == Piece::None);
    CHECK(board1.get_piece(Square::F1) == Piece::WhiteRook);

    board2.make_move(white_queenside_castling);
    CHECK(board2.get_piece(Square::E1) == Piece::None);
    CHECK(board2.get_piece(Square::C1) == Piece::WhiteKing);
    CHECK(board2.get_piece(Square::A1) == Piece::None);
    CHECK(board2.get_piece(Square::D1) == Piece::WhiteRook);

    board3.make_move(black_kingside_castling);
    CHECK(board3.get_piece(Square::E8) == Piece::None);
    CHECK(board3.get_piece(Square::G8) == Piece::BlackKing);
    CHECK(board3.get_piece(Square::H8) == Piece::None);
    CHECK(board3.get_piece(Square::F8) == Piece::BlackRook);

    board4.make_move(black_queenside_castling);
    CHECK(board4.get_piece(Square::E8) == Piece::None);
    CHECK(board4.get_piece(Square::C8) == Piece::BlackKing);
    CHECK(board4.get_piece(Square::A8) == Piece::None);
    CHECK(board4.get_piece(Square::D8) == Piece::BlackRook);
}

TEST_CASE("Core.Bitboard.Bitboard.MakeMove.EnPassant", "[Bitboard][MakeMove]") {
    Bitboard board1{FenString{"8/8/8/8/4Pp2/8/8/8 b - e3 0 1"}};

    Move b_capture_en_passant = Move::general_move(Square::F4, Square::E3, true, true);
    board1.make_move(b_capture_en_passant);
    CHECK(board1.get_piece(Square::F4) == Piece::None);
    CHECK(board1.get_piece(Square::E4) == Piece::None);
    CHECK(board1.get_piece(Square::E3) == Piece::BlackPawn);

    Bitboard board2{FenString{"8/8/8/Pp6/8/8/8/8 w - b6 0 1"}};
    Move w_capture_en_passant = Move::general_move(Square::A5, Square::B6, true, true);
    board2.make_move(w_capture_en_passant);
    CHECK(board2.get_piece(Square::A5) == Piece::None);
    CHECK(board2.get_piece(Square::B5) == Piece::None);
    CHECK(board2.get_piece(Square::B6) == Piece::WhitePawn);
}
