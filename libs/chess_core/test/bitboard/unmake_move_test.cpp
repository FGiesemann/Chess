/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include <catch2/catch_all.hpp>

#include "chess_core/bitboard.h"
#include "chess_core/fen.h"
#include "chess_core/move.h"

using namespace chess_core;

TEST_CASE("Core.Bitboard.Bitboard.UnmakeMove.SingleMove", "[Bitboard][UnmakeMove]") {
    Bitboard board{FenString::starting_position()};

    Move m = Move::general_move(Square::E2, Square::E4);
    const auto move_info = board.make_move(m);

    CHECK(board.get_piece(Square::E2) == Piece::None);
    CHECK(board.get_piece(Square::E4) == Piece::WhitePawn);

    board.unmake_move(move_info);
    CHECK(board.get_piece(Square::E2) == Piece::WhitePawn);
    CHECK(board.get_piece(Square::E4) == Piece::None);
}

TEST_CASE("Core.Bitboard.Bitboard.UnmakeMove.Capture", "[Bitboard][UnmakeMove]") {
    Bitboard board{FenString{"8/8/8/3p4/2B1P3/8/8/8 b - - 0 1"}};

    Move m = Move::general_move(Square::D5, Square::C4, true);
    const auto move_info = board.make_move(m);
    board.unmake_move(move_info);
    CHECK(board.get_piece(Square::D5) == Piece::BlackPawn);
    CHECK(board.get_piece(Square::C4) == Piece::WhiteBishop);
}

TEST_CASE("Core.Bitboard.Bitboard.UnmakeMove.EnPassant", "[Bitboard][UnmakeMove]") {
    Bitboard board{FenString{"8/8/8/8/4Pp2/8/8/8 b - e3 0 1"}};

    Move m = Move::general_move(Square::F4, Square::E3, true, true);
    const auto move_info = board.make_move(m);
    CHECK(board.get_piece(Square::F4) == Piece::None);
    CHECK(board.get_piece(Square::E3) == Piece::BlackPawn);
    CHECK(board.get_piece(Square::E4) == Piece::None);

    board.unmake_move(move_info);
    CHECK(board.get_piece(Square::F4) == Piece::BlackPawn);
    CHECK(board.get_piece(Square::E4) == Piece::WhitePawn);
    CHECK(board.get_piece(Square::E3) == Piece::None);
}

TEST_CASE("Core.Bitboard.Bitboard.UnmakeMove.Castling", "[Bitboard][UnmakeMove]") {
    FenString fen{"r3k2r/ppp2ppp/8/8/8/8/PPP2PPP/R3K2R w KQkq - 0 1"};
    Bitboard board1{fen};
    Bitboard board2{fen};
    Bitboard board3{fen};
    Bitboard board4{fen};

    Move white_kingside_castling = Move::castling_move(Square::E1, Square::G1, CastlingDirection::KingsideCastling);
    Move white_queenside_castling = Move::castling_move(Square::E1, Square::C1, CastlingDirection::QueensideCastling);
    Move black_kingside_castling = Move::castling_move(Square::E8, Square::G8, CastlingDirection::KingsideCastling);
    Move black_queenside_castling = Move::castling_move(Square::E8, Square::C8, CastlingDirection::QueensideCastling);

    const auto mi1 = board1.make_move(white_kingside_castling);
    board1.unmake_move(mi1);
    CHECK(board1.get_piece(Square::E1) == Piece::WhiteKing);
    CHECK(board1.get_piece(Square::G1) == Piece::None);
    CHECK(board1.get_piece(Square::H1) == Piece::WhiteRook);
    CHECK(board1.get_piece(Square::F1) == Piece::None);

    const auto mi2 = board2.make_move(white_queenside_castling);
    board2.unmake_move(mi2);
    CHECK(board2.get_piece(Square::E1) == Piece::WhiteKing);
    CHECK(board2.get_piece(Square::C1) == Piece::None);
    CHECK(board2.get_piece(Square::A1) == Piece::WhiteRook);
    CHECK(board2.get_piece(Square::D1) == Piece::None);

    const auto mi3 = board3.make_move(black_kingside_castling);
    board3.unmake_move(mi3);
    CHECK(board3.get_piece(Square::E8) == Piece::BlackKing);
    CHECK(board3.get_piece(Square::G8) == Piece::None);
    CHECK(board3.get_piece(Square::H8) == Piece::BlackRook);
    CHECK(board3.get_piece(Square::F8) == Piece::None);

    const auto mi4 = board4.make_move(black_queenside_castling);
    board4.unmake_move(mi4);
    CHECK(board4.get_piece(Square::E8) == Piece::BlackKing);
    CHECK(board4.get_piece(Square::C8) == Piece::None);
    CHECK(board4.get_piece(Square::A8) == Piece::BlackRook);
    CHECK(board4.get_piece(Square::D8) == Piece::None);
}

TEST_CASE("Core.Bitboard.Bitboard.UnmakeMove.Promotion", "[Bitboard][UnmakeMove]") {
    FenString fen{"5r2/4P3/8/8/8/8/8/8 w - - 0 1"};
    Bitboard board1{fen};
    Bitboard board2{fen};

    Move m1 = Move::promotion_move(Square::E7, Square::E8, PieceType::Queen);
    const auto mi1 = board1.make_move(m1);
    board1.unmake_move(mi1);
    CHECK(board1.get_piece(Square::E7) == Piece::WhitePawn);
    CHECK(board1.get_piece(Square::E8) == Piece::None);

    Move m2 = Move::promotion_move(Square::E7, Square::F8, PieceType::Queen, true);
    const auto mi2 = board2.make_move(m2);
    CHECK(board2.get_piece(Square::F8) == Piece::WhiteQueen);
    CHECK(board2.get_piece(Square::E7) == Piece::None);
    CHECK(board2.get_piece(Square::E8) == Piece::None);
    board2.unmake_move(mi2);
    CHECK(board2.get_piece(Square::E7) == Piece::WhitePawn);
    CHECK(board2.get_piece(Square::F8) == Piece::BlackRook);
    CHECK(board2.get_piece(Square::E8) == Piece::None);
}

TEST_CASE("Core.Bitboard.Bitboard.UnmakeMove.Sequence", "[Bitboard][UnmakeMove]") {
    Bitboard board{FenString::starting_position()};

    Move m1 = Move::general_move(Square::E2, Square::E4);
    Move m2 = Move::general_move(Square::D7, Square::D5);
    Move m3 = Move::general_move(Square::F1, Square::C4);
    Move m4 = Move::general_move(Square::E8, Square::D7);
    Move m5 = Move::general_move(Square::G1, Square::F3);
    Move m6 = Move::general_move(Square::D5, Square::C4, true);
    Move m7 = Move::castling_move(Square::E1, Square::G1, CastlingDirection::KingsideCastling);
    const auto mi1 = board.make_move(m1);
    const auto mi2 = board.make_move(m2);
    const auto mi3 = board.make_move(m3);
    const auto mi4 = board.make_move(m4);
    const auto mi5 = board.make_move(m5);
    const auto mi6 = board.make_move(m6);
    const auto mi7 = board.make_move(m7);

    CHECK(board.get_piece(Square::E1) == Piece::None);
    CHECK(board.get_piece(Square::G1) == Piece::WhiteKing);
    CHECK(board.get_piece(Square::H1) == Piece::None);
    CHECK(board.get_piece(Square::F1) == Piece::WhiteRook);

    board.unmake_move(mi7);
    CHECK(board.get_piece(Square::E1) == Piece::WhiteKing);
    CHECK(board.get_piece(Square::G1) == Piece::None);
    CHECK(board.get_piece(Square::H1) == Piece::WhiteRook);
    CHECK(board.get_piece(Square::F1) == Piece::None);

    board.unmake_move(mi6);
    CHECK(board.get_piece(Square::D5) == Piece::BlackPawn);
    CHECK(board.get_piece(Square::C4) == Piece::WhiteBishop);

    board.unmake_move(mi5);
    CHECK(board.get_piece(Square::F3) == Piece::None);
    CHECK(board.get_piece(Square::G1) == Piece::WhiteKnight);

    board.unmake_move(mi4);
    CHECK(board.get_piece(Square::E8) == Piece::BlackKing);
    CHECK(board.get_piece(Square::D7) == Piece::None);

    board.unmake_move(mi3);
    CHECK(board.get_piece(Square::F1) == Piece::WhiteBishop);
    CHECK(board.get_piece(Square::C4) == Piece::None);

    board.unmake_move(mi2);
    CHECK(board.get_piece(Square::D7) == Piece::BlackPawn);
    CHECK(board.get_piece(Square::D5) == Piece::None);

    board.unmake_move(mi1);
    CHECK(board.get_piece(Square::E2) == Piece::WhitePawn);
    CHECK(board.get_piece(Square::E4) == Piece::None);
}
