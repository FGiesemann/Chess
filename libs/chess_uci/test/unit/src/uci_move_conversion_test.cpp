/* ************************************************************************** *
 * Chess UCI                                                                  *
 * Universal Chess Interface for Chess Engines                                *
 * ************************************************************************** */

#include "chess_uci/move.h"
#include <catch2/catch_test_macros.hpp>

#include <chess_core_io/move_io.h>

using namespace chess_uci;
using namespace chess_core;

namespace {

auto check_move_conversion(const UCIMove &move, const Move &expected_move, const Position &position) -> void {
    auto converted = convert_move(move, position);
    REQUIRE(converted.has_value());
    REQUIRE(converted.value() == expected_move);
}

auto check_unchecked_conversion(const UCIMove &move, const Position &position) -> void {
    auto converted_opt = convert_legal_move(move, position);
    REQUIRE(converted_opt.has_value());
    const auto &converted = converted_opt.value();
    auto reference = convert_move(move, position).value_or(Move{});
    CHECK(converted == reference);
}

} // namespace

TEST_CASE("UCI.Move.Conversion.Full", "[move_conversion]") {
    const auto position = Position{FenString{"r3k3/pp4p1/2nb1q1r/8/1Pp3B1/4N3/4P1p1/RN1QK2R b KQq b3 0 1"}};

    check_move_conversion(UCIMove{Square::D6, Square::H2}, Move::general_move(Square::D6, Square::H2), position);
    check_move_conversion(UCIMove{Square::C6, Square::B4}, Move::general_move(Square::C6, Square::B4, true), position);
    check_move_conversion(UCIMove{Square::G2, Square::G1, PieceType::Queen}, Move::promotion_move(Square::G2, Square::G1, PieceType::Queen), position);
    CHECK_FALSE(convert_move(UCIMove{Square::E6, Square::E4}, position).has_value());
}

TEST_CASE("UCI.Move.Conversion.Unchecked", "[move_conversion]") {
    const auto position = Position{FenString{"r3k3/pp4p1/2nb1q1r/8/1Pp3B1/4N3/4P1p1/RN1QK2R b KQq b3 0 1"}};

    check_unchecked_conversion(UCIMove{Square::D6, Square::H2}, position);
    check_unchecked_conversion(UCIMove{Square::C6, Square::B4}, position);
    check_unchecked_conversion(UCIMove{Square::G2, Square::G1, PieceType::Queen}, position);
    check_unchecked_conversion(UCIMove{Square::C4, Square::B3}, position);
}

TEST_CASE("UCI.Move.Conversion.Unchecked.Castling", "[move_conversion]") {
    const auto position = Position{FenString{"rnb1k2r/ppp3pp/3p4/4q3/7P/2N2K2/PPP1P1P1/R2Q1BNR b kq - 0 1"}};

    check_unchecked_conversion(UCIMove{Square::E8, Square::G8}, position);
}
