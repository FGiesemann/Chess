/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include <catch2/catch_all.hpp>

#include "chess_core/bitboard.h"
#include "chess_core/move.h"
#include "chess_core/position.h"

using namespace chess_core;

TEST_CASE("Core.Position.MakeMove", "[Position][MakeMove]") {
    Position position{FenString::starting_position()};

    Move m1 = Move::pawn_double_step(Square::E2, Square::E4);

    position.make_move(m1);
    CHECK(position.board().get_piece(Square::E2) == Piece::None);
    CHECK(position.board().get_piece(Square::E4) == Piece::WhitePawn);
    CHECK(position.castling_rights() == CastlingRights::all());
    CHECK(position.side_to_move() == Color::Black);
    CHECK(position.en_passant_target() == Square::E3);
    CHECK(position.halfmove_clock() == 0);
    CHECK(position.fullmove_number() == 1);

    Move m2 = Move::pawn_double_step(Square::D7, Square::D5);

    position.make_move(m2);
    CHECK(position.board().get_piece(Square::D7) == Piece::None);
    CHECK(position.board().get_piece(Square::D5) == Piece::BlackPawn);
    CHECK(position.castling_rights() == CastlingRights::all());
    CHECK(position.side_to_move() == Color::White);
    CHECK(position.en_passant_target() == Square::D6);
    CHECK(position.halfmove_clock() == 0);
    CHECK(position.fullmove_number() == 2);

    Move m3 = Move::general_move(Square::F1, Square::C4);

    position.make_move(m3);
    CHECK(position.board().get_piece(Square::F1) == Piece::None);
    CHECK(position.board().get_piece(Square::C4) == Piece::WhiteBishop);
    CHECK(position.castling_rights() == CastlingRights::all());
    CHECK(position.side_to_move() == Color::Black);
    CHECK_FALSE(position.en_passant_target().valid());
    CHECK(position.halfmove_clock() == 1);
    CHECK(position.fullmove_number() == 2);

    Move m4 = Move::general_move(Square::E8, Square::D7);

    position.make_move(m4);
    CHECK(position.board().get_piece(Square::E8) == Piece::None);
    CHECK(position.board().get_piece(Square::D7) == Piece::BlackKing);
    CHECK(position.castling_rights()['K']);
    CHECK(position.castling_rights()['Q']);
    CHECK_FALSE(position.castling_rights()['k']);
    CHECK_FALSE(position.castling_rights()['q']);
    CHECK(position.side_to_move() == Color::White);
    CHECK_FALSE(position.en_passant_target().valid());
    CHECK(position.halfmove_clock() == 2);
    CHECK(position.fullmove_number() == 3);

    Move m5 = Move::general_move(Square::G1, Square::F3);

    position.make_move(m5);
    CHECK(position.board().get_piece(Square::G1) == Piece::None);
    CHECK(position.board().get_piece(Square::F3) == Piece::WhiteKnight);
    CHECK(position.castling_rights()['K']);
    CHECK(position.castling_rights()['Q']);
    CHECK_FALSE(position.castling_rights()['k']);
    CHECK_FALSE(position.castling_rights()['q']);
    CHECK(position.side_to_move() == Color::Black);
    CHECK_FALSE(position.en_passant_target().valid());
    CHECK(position.halfmove_clock() == 3);
    CHECK(position.fullmove_number() == 3);

    Move m6 = Move::general_move(Square::D5, Square::C4, true);

    position.make_move(m6);
    CHECK(position.board().get_piece(Square::D5) == Piece::None);
    CHECK(position.board().get_piece(Square::C4) == Piece::BlackPawn);
    CHECK(position.castling_rights()['K']);
    CHECK(position.castling_rights()['Q']);
    CHECK_FALSE(position.castling_rights()['k']);
    CHECK_FALSE(position.castling_rights()['q']);
    CHECK(position.side_to_move() == Color::White);
    CHECK_FALSE(position.en_passant_target().valid());
    CHECK(position.halfmove_clock() == 0);
    CHECK(position.fullmove_number() == 4);

    Move m7 = Move::castling_move(Square::E1, Square::G1, CastlingDirection::KingsideCastling);

    position.make_move(m7);
    CHECK(position.board().get_piece(Square::E1) == Piece::None);
    CHECK(position.board().get_piece(Square::G1) == Piece::WhiteKing);
    CHECK(position.board().get_piece(Square::H1) == Piece::None);
    CHECK(position.board().get_piece(Square::F1) == Piece::WhiteRook);
    CHECK_FALSE(position.castling_rights()['K']);
    CHECK_FALSE(position.castling_rights()['Q']);
    CHECK_FALSE(position.castling_rights()['k']);
    CHECK_FALSE(position.castling_rights()['q']);
    CHECK(position.side_to_move() == Color::Black);
    CHECK_FALSE(position.en_passant_target().valid());
    CHECK(position.halfmove_clock() == 1);
    CHECK(position.fullmove_number() == 4);
}

TEST_CASE("Core.Position.MakeMove.Castling Rights", "[Position][MakeMove]") {
    Position position{FenString{"r3k2r/8/8/8/8/2B3n1/8/R3K2R w KQkq - 0 1"}};

    Move m1 = Move::general_move(Square::C3, Square::H8, true);

    position.make_move(m1);
    CHECK(position.castling_rights()['K']);
    CHECK(position.castling_rights()['Q']);
    CHECK_FALSE(position.castling_rights()['k']);
    CHECK(position.castling_rights()['q']);

    Move m2 = Move::general_move(Square::G3, Square::H1, true);

    position.make_move(m2);
    CHECK_FALSE(position.castling_rights()['K']);
    CHECK(position.castling_rights()['Q']);
    CHECK_FALSE(position.castling_rights()['k']);
    CHECK(position.castling_rights()['q']);

    Move m3 = Move::general_move(Square::A1, Square::A8, true);

    position.make_move(m3);
    CHECK_FALSE(position.castling_rights()['K']);
    CHECK_FALSE(position.castling_rights()['Q']);
    CHECK_FALSE(position.castling_rights()['k']);
    CHECK_FALSE(position.castling_rights()['q']);
}
