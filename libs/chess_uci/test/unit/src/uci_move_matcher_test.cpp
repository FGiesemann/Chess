/* ************************************************************************** *
 * Chess UCI                                                                  *
 * Universal Chess Interface for Chess Engines                                *
 * ************************************************************************** */

#include "chess_uci/move.h"
#include <catch2/catch_test_macros.hpp>

using namespace chess_uci;
using namespace chess_core;

TEST_CASE("UCI.Move.Matcher.Simple", "[move_matcher]") {
    CHECK(uci_move_matches(UCIMove{Square::E2, Square::E4}, Move::pawn_double_step(Square::E2, Square::E4)));
    CHECK_FALSE(uci_move_matches(UCIMove{Square::A3, Square::E7}, Move::general_move(Square::A4, Square::B4)));
}

TEST_CASE("UCI.Move.Matcher.Promotion", "[move_matcher]") {
    CHECK(uci_move_matches(UCIMove{Square::C2, Square::C1, PieceType::Queen}, Move::promotion_move(Square::C2, Square::C1, PieceType::Queen)));
    CHECK_FALSE(uci_move_matches(UCIMove{Square::D2, Square::D1}, Move::promotion_move(Square::D2, Square::D1, PieceType::Queen)));
    CHECK_FALSE(uci_move_matches(UCIMove{Square::E7, Square::E8, PieceType::Queen}, Move::general_move(Square::E7, Square::E8)));
}
