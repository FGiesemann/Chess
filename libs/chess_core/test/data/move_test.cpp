/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include <catch2/catch_all.hpp>

#include "chess_core/move.h"

using namespace chess_core;

TEST_CASE("Core.Data.Move.Comparison", "[Move][Compare]") {
    Move m1 = Move::pawn_double_step(Square::E2, Square::E4);
    Move m2 = Move::pawn_double_step(Square::E2, Square::E4);

    CHECK(is_moving_same_piece(m1, m2));

    m1.set_source(Square::A1);
    CHECK_FALSE(is_moving_same_piece(m1, m2));

    m1.set_source(Square::E2);
    m2.set_target(Square::F3);
    CHECK_FALSE(is_moving_same_piece(m1, m2));

    m2.set_capture();
    CHECK_FALSE(is_moving_same_piece(m1, m2));

    m1.set_capture();
    m1.set_en_passant_capture();
    CHECK_FALSE(is_moving_same_piece(m1, m2));

    m1.set_target(Square::F3);
    m2.set_en_passant_capture();
    CHECK(is_moving_same_piece(m1, m2));
}
