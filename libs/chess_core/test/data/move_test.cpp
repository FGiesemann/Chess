/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include <catch2/catch_all.hpp>

#include "chess_core/move.h"

using namespace chess_core;

namespace {

auto check_move(const FullMove &full_move, Move move) -> void {
    CHECK(full_move.source == move.source());
    CHECK(full_move.target == move.target());
    CHECK(full_move.is_capture() == move.is_capture());
    CHECK(full_move.en_passant_capture == move.is_en_passant_capture());
    CHECK(full_move.is_castling() == move.is_castling());
    if (full_move.is_castling()) {
        CHECK(full_move.castling_direction() == move.castling_direction());
    }
}

} // namespace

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

TEST_CASE("Core.Data.Move.FullMove -> Move conversion", "[Move]") {
    FullMove full_move1{
        .source = Square::A1,
        .target = Square::A4,
        .moving_piece = Piece::WhiteRook,
        .captured_piece = Piece::None,
        .promoted_piece = Piece::None,
        .en_passant_capture = false,
    };
    check_move(full_move1, move(full_move1));
    FullMove full_move2{
        .source = Square::C2,
        .target = Square::D1,
        .moving_piece = Piece::BlackPawn,
        .captured_piece = Piece::WhiteKnight,
        .promoted_piece = Piece::BlackQueen,
        .en_passant_capture = false,
    };
    check_move(full_move2, move(full_move2));
}
