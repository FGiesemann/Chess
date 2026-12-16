/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include <catch2/catch_all.hpp>

#include "chess_core/bitboard.h"
#include "chess_core/fen.h"
#include "chess_core/move.h"
#include "chess_core/position.h"

using namespace chess_core;

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.Knight (no check)", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"2k1n3/6N1/8/1P1b1r2/3P4/2N5/4q3/KP6 w - - 0 1"}};
    MoveList moves1{};
    position1.board().all_knight_moves(moves1, position1.state());
    CHECK(moves1.size() == 10);
    CHECK(move_list_contains(moves1, Move::general_move(Square::C3, Square::A4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C3, Square::D5, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C3, Square::E4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C3, Square::E2, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C3, Square::D1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C3, Square::A2)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G7, Square::E8, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G7, Square::H5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G7, Square::F5, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G7, Square::E6)));

    Position position2{FenString{"8/2p5/1P3q2/3n4/5P1r/2N1B3/6n1/8 b - - 0 1"}};
    MoveList moves2{};
    position2.board().all_knight_moves(moves2, position2.state());
    CHECK(moves2.size() == 9);
    CHECK(move_list_contains(moves2, Move::general_move(Square::D5, Square::E7)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::D5, Square::F4, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::D5, Square::E3, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::D5, Square::C3, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::D5, Square::B4)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::D5, Square::B6, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::G2, Square::F4, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::G2, Square::E1)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::G2, Square::E3, true)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.King (no check)", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"8/1b1P4/2k5/8/5P2/5K2/4p3/8 w - - 0 1"}};
    MoveList moves1{};
    position1.board().all_king_moves(moves1, position1.state());
    CHECK(moves1.size() == 7);
    CHECK(move_list_contains(moves1, Move::general_move(Square::F3, Square::E4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F3, Square::G4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F3, Square::G3)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F3, Square::G2)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F3, Square::F2)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F3, Square::E2, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F3, Square::E3)));

    Position position2{FenString{"8/1b1P4/2k5/8/5P2/5K2/4p3/8 b - - 0 1"}};
    MoveList moves2{};
    position2.board().all_king_moves(moves2, position2.state());
    CHECK(moves2.size() == 7);
    CHECK(move_list_contains(moves2, Move::general_move(Square::C6, Square::C7)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::C6, Square::D7, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::C6, Square::D6)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::C6, Square::D5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::C6, Square::C5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::C6, Square::B5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::C6, Square::B6)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.King Castling.No Check", "[Bitboard][MoveGeneration]") {
    Position position{FenString{"8/8/8/8/8/8/8/R3K2R w KQkq - 0 1"}};
    MoveList moves{};
    position.board().all_king_moves(moves, position.state());
    CHECK(moves.size() == 7);
    CHECK(move_list_contains(moves, Move::castling_move(Square::E1, Square::C1, CastlingDirection::QueensideCastling)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::D1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::D2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::E2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::F2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::F1)));
    CHECK(move_list_contains(moves, Move::castling_move(Square::E1, Square::G1, CastlingDirection::KingsideCastling)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.King Castling.King in Check", "[Bitboard][MoveGeneration]") {
    Position position{FenString{"4r3/8/8/8/8/8/8/R3K2R w KQkq - 0 1"}};
    MoveList moves{};
    position.board().all_king_moves(moves, position.state());
    CHECK(moves.size() == 4);
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::D1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::D2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::F1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::F2)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.King Castling.Through Check", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"r3k2r/8/8/8/7B/8/8/8 b KQkq - 0 1"}};
    MoveList moves1{};
    position1.board().all_king_moves(moves1, position1.state());
    CHECK(moves1.size() == 4);
    CHECK(move_list_contains(moves1, Move::general_move(Square::E8, Square::D7)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::E8, Square::F7)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::E8, Square::F8)));
    CHECK(move_list_contains(moves1, Move::castling_move(Square::E8, Square::G8, CastlingDirection::KingsideCastling)));

    Position position2{FenString{"8/8/8/2q5/8/8/8/R3K2R w KQkq - 0 1"}};
    MoveList moves2{};
    position2.board().all_king_moves(moves2, position2.state());
    CHECK(moves2.size() == 4);
    CHECK(move_list_contains(moves2, Move::general_move(Square::E1, Square::D1)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::E1, Square::D2)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::E1, Square::E2)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::E1, Square::F1)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.King Castling.Not Allowed", "[Bitboard][MoveGeneration]") {
    Position position{FenString{"r3k2r/8/8/8/7B/8/8/8 b KQq - 0 1"}};
    MoveList moves{};
    position.board().all_king_moves(moves, position.state());
    CHECK(moves.size() == 3);
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::D7)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::F7)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E8, Square::F8)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.King Castling.Blocked", "[Bitboard][MoveGeneration]") {
    Position position{FenString{"rnbqkbnr/pppppppp/8/8/8/2NP4/1P6/R1B1K1NR w KQkq - 0 1"}};
    MoveList moves{};
    position.board().all_king_moves(moves, position.state());
    CHECK(moves.size() == 5);
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::D1)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::D2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::E2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::F2)));
    CHECK(move_list_contains(moves, Move::general_move(Square::E1, Square::F1)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.SlidingPieces.Rook (no check)", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"8/5b2/2p1P2P/8/1pP2Rp1/6p1/3b4/8 w - - 0 1"}};
    MoveList moves1{};
    position1.board().all_sliding_moves(Piece::WhiteRook, Square::F4, moves1);
    CHECK(moves1.size() == 9);
    CHECK(move_list_contains(moves1, Move::general_move(Square::F4, Square::F1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F4, Square::F2)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F4, Square::F3)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F4, Square::G4, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F4, Square::F5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F4, Square::F6)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F4, Square::F7, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F4, Square::E4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F4, Square::D4)));

    Position position2{FenString{"rnbqkbnr/pppppppp/8/8/8/N7/PPPPPPPP/R1BQKBNR b KQkq - 0 1"}};
    MoveList moves2{};
    position2.board().all_sliding_moves(Piece::BlackRook, Square::H8, moves2);
    CHECK(moves2.empty());
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.SlidingPieces.Bishop (no check)", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"8/5b2/2p1P2P/8/1pP2Rp1/6p1/3b4/8 b - - 0 1"}};
    MoveList moves1{};
    position1.board().all_sliding_moves(Piece::BlackBishop, Square::D2, moves1);
    CHECK(moves1.size() == 5);
    CHECK(move_list_contains(moves1, Move::general_move(Square::D2, Square::C3)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D2, Square::C1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D2, Square::E1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D2, Square::E3)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D2, Square::F4, true)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.SlidingPieces.Queen (no check)", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"1q4pr/2P3p1/1np1brNR/8/2Q2Pp1/3p4/2P1P1bn/8 w - - 0 1"}};
    MoveList moves1{};
    position1.board().all_sliding_moves(Piece::WhiteQueen, Square::C4, moves1);
    CHECK(moves1.size() == 14);
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::A2)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::B3)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::D5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::E6, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::A6)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::B5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::D3, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::A4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::B4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::D4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::E4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::C3)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::C5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C4, Square::C6, true)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.Pawn.Single Step", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"8/3p2p1/1p1p4/2p3Pp/P3Pp1P/2PP2p1/P2P4/8 w - - 0 1"}};
    MoveList moves1;
    position1.board().all_pawn_moves(moves1, position1.state());
    CHECK(moves1.size() == 6);
    CHECK(move_list_contains(moves1, Move::general_move(Square::A2, Square::A3)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::A4, Square::A5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C3, Square::C4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D3, Square::D4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::E4, Square::E5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G5, Square::G6)));

    Position position2{FenString{"8/3p2p1/1p1p4/2p3Pp/P3Pp1P/2PP2p1/P2P4/8 b - - 0 1"}};
    MoveList moves2;
    position2.board().all_pawn_moves(moves2, position2.state());
    CHECK(moves2.size() == 6);
    CHECK(move_list_contains(moves2, Move::general_move(Square::B6, Square::B5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::C5, Square::C4)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::D6, Square::D5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::F4, Square::F3)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::G7, Square::G6)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::G3, Square::G2)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.Pawn.Double Step", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"3b4/p1p1p1pp/3pn3/1p5r/1P5N/3B1P2/P2PP1PP/6Q1 w - - 0 1"}};
    MoveList moves1;
    position1.board().all_pawn_moves(moves1, position1.state());
    CHECK(moves1.size() == 8);
    CHECK(move_list_contains(moves1, Move::general_move(Square::A2, Square::A3)));
    CHECK(move_list_contains(moves1, Move::pawn_double_step(Square::A2, Square::A4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::E2, Square::E3)));
    CHECK(move_list_contains(moves1, Move::pawn_double_step(Square::E2, Square::E4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F3, Square::F4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G2, Square::G3)));
    CHECK(move_list_contains(moves1, Move::pawn_double_step(Square::G2, Square::G4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H2, Square::H3)));

    Position position2{FenString{"3b4/p1p1p1pp/3pn3/1p5r/1P5N/3B1P2/P2PP1PP/6Q1 b - - 0 1"}};
    MoveList moves2;
    position2.board().all_pawn_moves(moves2, position2.state());
    CHECK(moves2.size() == 8);
    CHECK(move_list_contains(moves2, Move::general_move(Square::A7, Square::A6)));
    CHECK(move_list_contains(moves2, Move::pawn_double_step(Square::A7, Square::A5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::C7, Square::C6)));
    CHECK(move_list_contains(moves2, Move::pawn_double_step(Square::C7, Square::C5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::D6, Square::D5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::G7, Square::G6)));
    CHECK(move_list_contains(moves2, Move::pawn_double_step(Square::G7, Square::G5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::H7, Square::H6)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.Pawn.Captures", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"8/3n3p/1p1Pn2q/P3rPp1/1B1r2b1/b1P5/7P/8 w - g6 0 1"}};
    MoveList moves1;
    position1.board().all_pawn_moves(moves1, position1.state());
    CHECK(moves1.size() == 9);
    CHECK(move_list_contains(moves1, Move::general_move(Square::A5, Square::A6)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::A5, Square::B6, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C3, Square::C4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C3, Square::D4, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F5, Square::E6, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F5, Square::F6)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::F5, Square::G6, true, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H2, Square::H3)));
    CHECK(move_list_contains(moves1, Move::pawn_double_step(Square::H2, Square::H4)));

    Position position2{FenString{"4Q3/1p1ppp2/N1Bn1R1R/5B2/p4pPp/1N5P/8/8 b - g3 0 1"}};
    MoveList moves2;
    position2.board().all_pawn_moves(moves2, position2.state());
    CHECK(moves2.size() == 13);
    CHECK(move_list_contains(moves2, Move::general_move(Square::A4, Square::A3)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::A4, Square::B3, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::B7, Square::A6, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::B7, Square::B6)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::B7, Square::B5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::B7, Square::C6, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::D7, Square::C6, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::E7, Square::E6)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::E7, Square::E5)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::E7, Square::F6, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::F4, Square::F3)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::F4, Square::G3, true, true)));
    CHECK(move_list_contains(moves2, Move::general_move(Square::H4, Square::G3, true, true)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.Pawn.Promotions", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"R2r1N2/PPP1P3/6P1/8/8/p7/3pp2p/2n2R2 w - - 0 1"}};
    MoveList moves1;
    position1.board().all_pawn_moves(moves1, position1.state());
    CHECK(moves1.size() == 21);
    CHECK_THAT(moves1, Catch::Matchers::Contains(Move::promotion_move(Square::B7, Square::B8, PieceType::Queen)));
    CHECK(move_list_contains_promotions(moves1, Move::general_move(Square::B7, Square::B8)));
    CHECK(move_list_contains_promotions(moves1, Move::general_move(Square::C7, Square::C8)));
    CHECK(move_list_contains_promotions(moves1, Move::general_move(Square::C7, Square::D8, true)));
    CHECK(move_list_contains_promotions(moves1, Move::general_move(Square::E7, Square::D8, true)));
    CHECK(move_list_contains_promotions(moves1, Move::general_move(Square::E7, Square::E8)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G6, Square::G7)));

    Position position2{FenString{"R2r1N2/PPP1P3/6P1/8/8/p7/3pp2p/2n2R2 b - - 0 1"}};
    MoveList moves2;
    position2.board().all_pawn_moves(moves2, position2.state());
    CHECK(moves2.size() == 17);
    CHECK(move_list_contains(moves2, Move::general_move(Square::A3, Square::A2)));
    CHECK(move_list_contains_promotions(moves2, Move::general_move(Square::D2, Square::D1)));
    CHECK(move_list_contains_promotions(moves2, Move::general_move(Square::E2, Square::E1)));
    CHECK(move_list_contains_promotions(moves2, Move::general_move(Square::E2, Square::F1, true)));
    CHECK(move_list_contains_promotions(moves2, Move::general_move(Square::H2, Square::H1)));
}

TEST_CASE("Core.Bitboard.Bitboard.MoveGeneration.Check After Move", "[Bitboard][MoveGeneration]") {
    Position position1{FenString{"2k2r2/3bp1q1/1bN5/8/8/4P1NQ/8/r2R2K1 w - - 0 1"}};
    MoveList moves1 = position1.board().all_legal_moves(position1.state());
    CHECK(moves1.size() == 29);

    CHECK(move_list_contains(moves1, Move::general_move(Square::C6, Square::B8)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C6, Square::D8)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C6, Square::A7)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C6, Square::E7, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C6, Square::E5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C6, Square::A5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C6, Square::B4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::C6, Square::D4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D1, Square::A1, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D1, Square::B1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D1, Square::C1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D1, Square::E1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::D1, Square::F1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G1, Square::G2)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G1, Square::H2)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::G1, Square::H1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::D7, true)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::E6)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::F5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::G4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::H2)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::H1)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::H4)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::H5)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::H6)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::H7)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::H8)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::G2)));
    CHECK(move_list_contains(moves1, Move::general_move(Square::H3, Square::F1)));

    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::D1, Square::D2)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::D1, Square::D3)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::D1, Square::D4)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::D1, Square::D5)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::D1, Square::D6)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::D1, Square::D7, true)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::E3, Square::E4)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::G3, Square::F1)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::G3, Square::H1)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::G3, Square::E2)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::G3, Square::E4)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::G3, Square::F5)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::G3, Square::H5)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::G1, Square::F1)));
    CHECK_FALSE(move_list_contains(moves1, Move::general_move(Square::G1, Square::F2)));
}
