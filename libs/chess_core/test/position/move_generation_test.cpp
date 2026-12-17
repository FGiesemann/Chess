/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include <catch2/catch_all.hpp>

#include "chess_core/fen.h"
#include "chess_core/move.h"
#include "chess_core/position.h"

using namespace chess_core;

TEST_CASE("Core.Position.Bitboard.MoveGeneration (1)", "[Position][MoveGeneration]") {
    Position position{FenString{"2k2r2/3bp1q1/1bN5/8/8/4P1NQ/8/r2R2K1 w - - 0 1"}};
    MoveList moves = position.all_legal_moves();
    CHECK(moves.size() == 29);

    CHECK(move_list_contains(moves, Move::general_move(Square::C6, Square::B8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::C6, Square::D8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::C6, Square::A7)));
    CHECK(move_list_contains(moves, Move::general_move(Square::C6, Square::E7, true)));
    CHECK(move_list_contains(moves, Move::general_move(Square::C6, Square::E5)));
    CHECK(move_list_contains(moves, Move::general_move(Square::C6, Square::A5)));
    CHECK(move_list_contains(moves, Move::general_move(Square::C6, Square::B4)));
    CHECK(move_list_contains(moves, Move::general_move(Square::C6, Square::D4)));
    CHECK(move_list_contains(moves, Move::general_move(Square::D1, Square::A1, true)));
    CHECK(move_list_contains(moves, Move::general_move(Square::D1, Square::B1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::D1, Square::C1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::D1, Square::E1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::D1, Square::F1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::G1, Square::G2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::G1, Square::H2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::G1, Square::H1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::D7, true)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::E6)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::F5)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::G4)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::H2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::H1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::H4)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::H5)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::H6)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::H7)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::H8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::G2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::H3, Square::F1)));

    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::D1, Square::D2)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::D1, Square::D3)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::D1, Square::D4)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::D1, Square::D5)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::D1, Square::D6)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::D1, Square::D7, true)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::E3, Square::E4)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::G3, Square::F1)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::G3, Square::H1)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::G3, Square::E2)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::G3, Square::E4)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::G3, Square::F5)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::G3, Square::H5)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::G1, Square::F1)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::G1, Square::F2)));
}

TEST_CASE("Core.Position.Bitboard.MoveGeneration (2)", "[Position][MoveGeneration]") {
    Position position{FenString{"2k1r3/3p1N2/2b2pn1/q2N3P/1P2PQ2/P1R5/3B1P1p/R3K3 b - - 0 1"}};
    MoveList moves = position.all_legal_moves();
    CHECK(moves.size() == 33);

    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::A8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::A7)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::A6)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::A4)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::A3, true)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::B4, true)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::D8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::C7)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::B6)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::B5)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::C5)));
    CHECK(move_list_contains(moves, Move::general_move(Square::A5, Square::D5, true)));

    CHECK(move_list_contains(moves, Move::general_move(Square::C8, Square::B7)));

    CHECK(move_list_contains(moves, Move::general_move(Square::D7, Square::D6)));

    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::D8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::F8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::G8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::H8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::E7)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::E6)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::E5)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::E4, true)));

    CHECK(move_list_contains(moves, Move::general_move(Square::F6, Square::F5)));

    CHECK(move_list_contains(moves, Move::general_move(Square::G6, Square::F8)));
    CHECK(move_list_contains(moves, Move::general_move(Square::G6, Square::E7)));
    CHECK(move_list_contains(moves, Move::general_move(Square::G6, Square::E5)));
    CHECK(move_list_contains(moves, Move::general_move(Square::G6, Square::F4, true)));
    CHECK(move_list_contains(moves, Move::general_move(Square::G6, Square::H4)));
    CHECK(move_list_contains(moves, Move::general_move(Square::G6, Square::H8)));

    CHECK(move_list_contains_promotions(moves, Move::general_move(Square::H2, Square::H1)));

    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::E8, Square::B8)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::E8, Square::C7)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::E8, Square::D8, true)));

    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::C6, Square::A8)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::C6, Square::B7)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::C6, Square::B5)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::C6, Square::A4)));
    CHECK_FALSE(move_list_contains(moves, Move::general_move(Square::C6, Square::D5, true)));
}
