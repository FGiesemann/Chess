/* ************************************************************************** *
 * Chess Game                                                                 *
 * Representation of a single game of chess                                   *
 * ************************************************************************** */

#include <catch2/catch_all.hpp>

#include "chess_core/bitboard.h"
#include "chess_core/fen.h"
#include "chess_core/position.h"
#include "chess_core_io/chess_core_io.h"

#include "chess_game/san.h"

using namespace chess_game;
using namespace chess_core;

namespace {

auto check_san_move(const Move &move, const SANMove &san_move, const MoveList &moves, const Bitboard &board) -> void {
    CAPTURE(move);
    CAPTURE(san_move.san_string);
    const auto generated_san_move = generate_san_move(move, moves, board);
    REQUIRE(generated_san_move.has_value());
    CAPTURE(generated_san_move.value().san_string);
    CHECK(generated_san_move.value() == san_move);
}

} // namespace

TEST_CASE("Game.SAN.Generator.Pawn Moves.Simple", "[san]") {
    const Position position{FenString{"r1q1krn1/1p4b1/2pn1p2/pP2p1p1/1N1pPP2/2Q2N2/1pP2PPP/5RK1 w - - 0 1"}};
    const auto moves = position.all_legal_moves();

    check_san_move(Move::general_move(Square::F4, Square::F5), SANMove{.san_string{"f5"}, .moving_piece = Piece::WhitePawn, .target_square = Square::F5}, moves, position.board());
    check_san_move(
        Move::pawn_double_step(Square::H2, Square::H4), SANMove{.san_string{"h4"}, .moving_piece = Piece::WhitePawn, .target_square = Square::H4}, moves, position.board()
    );
    check_san_move(
        Move::general_move(Square::B5, Square::C6, true), SANMove{.san_string{"bxc6"}, .moving_piece = Piece::WhitePawn, .target_square = Square::C6, .capturing = true}, moves,
        position.board()
    );
}

TEST_CASE("Game.SAN.Generator.Pawn Moves.General", "[san]") {
    const Position position{FenString{"r1q1krn1/1p4b1/2pn1p2/pP2p1p1/1N1pPP2/2Q2N2/1pP2PPP/5RK1 b - e3 0 1"}};
    const auto moves = position.all_legal_moves();

    check_san_move(
        Move::promotion_move(Square::B2, Square::B1, PieceType::Queen),
        SANMove{.san_string{"b1=Q"}, .moving_piece = Piece::BlackPawn, .target_square = Square::B1, .promotion = Piece::BlackQueen}, moves, position.board()
    );
    check_san_move(
        Move::general_move(Square::A5, Square::B4, true), SANMove{.san_string{"axb4"}, .moving_piece = Piece::BlackPawn, .target_square = Square::B4, .capturing = true}, moves,
        position.board()
    );
    check_san_move(
        Move::general_move(Square::E5, Square::F4, true), SANMove{.san_string{"exf4"}, .moving_piece = Piece::BlackPawn, .target_square = Square::F4, .capturing = true}, moves,
        position.board()
    );
    check_san_move(
        Move::general_move(Square::D4, Square::E3, true, true), SANMove{.san_string{"dxe3"}, .moving_piece = Piece::BlackPawn, .target_square = Square::E3, .capturing = true},
        moves, position.board()
    );
}

TEST_CASE("Game.SAN.Generator.Pawn Moves.Promotion with Capture", "[san]") {
    const Position position{FenString{"4rk1r/pppP1pp1/3p2n1/q6p/3N3P/2N5/PPP3P1/1K2R2R w - - 0 1"}};
    const auto moves = position.all_legal_moves();

    check_san_move(
        Move::promotion_move(Square::D7, Square::E8, PieceType::Queen, true),
        SANMove{.san_string{"dxe8=Q"}, .moving_piece = Piece::WhitePawn, .target_square = Square::E8, .capturing = true, .promotion = Piece::WhiteQueen}, moves, position.board()
    );
}

TEST_CASE("Game.SAN.Generator.Simple Piece Moves", "[san]") {
    const Position position{FenString{"5k2/2b5/4rN2/1n5b/5N2/1q5r/2R2Q2/4B3 w - - 0 1"}};
    const auto moves = position.all_legal_moves();

    check_san_move(Move::general_move(Square::C2, Square::C4), SANMove{.san_string{"Rc4"}, .moving_piece = Piece::WhiteRook, .target_square = Square::C4}, moves, position.board());
    check_san_move(
        Move::general_move(Square::F6, Square::H7), SANMove{.san_string{"Nh7"}, .moving_piece = Piece::WhiteKnight, .target_square = Square::H7}, moves, position.board()
    );
    check_san_move(
        Move::general_move(Square::E1, Square::B4), SANMove{.san_string{"Bb4"}, .moving_piece = Piece::WhiteBishop, .target_square = Square::B4}, moves, position.board()
    );
    check_san_move(
        Move::general_move(Square::F4, Square::E6, true), SANMove{.san_string{"Nxe6"}, .moving_piece = Piece::WhiteKnight, .target_square = Square::E6, .capturing = true}, moves,
        position.board()
    );
}

TEST_CASE("Game.SAN.Generator.Disambiguation", "[san]") {
    Position position{FenString{"4k3/8/2r2n2/4P2q/B7/n7/3nq2q/n4r2 b - - 0 1"}};
    const auto moves = position.all_legal_moves();

    check_san_move( // no disambiguation necessary, rook on c6 is pinned
        Move::general_move(Square::F1, Square::C1),
        SANMove{.san_string{"Rc1"}, .moving_piece = Piece::BlackRook, .target_square = Square::C1}, moves, position.board());
    check_san_move( // file disambiguation
        Move::general_move(Square::D2, Square::E4),
        SANMove{.san_string{"Nde4"}, .moving_piece = Piece::BlackKnight, .target_square = Square::E4, .disambiguation_file = File{'d'}}, moves, position.board());
    check_san_move( // rank disambiguation
        Move::general_move(Square::A3, Square::C2),
        SANMove{.san_string{"N3c2"}, .moving_piece = Piece::BlackKnight, .target_square = Square::C2, .disambiguation_rank = Rank{2}}, moves, position.board());
    check_san_move( // square disambiguation
        Move::general_move(Square::H5, Square::E5, true),
        SANMove{.san_string{"Qh5xe5"}, .moving_piece = Piece::BlackQueen, .target_square = Square::E5, .capturing = true, .disambiguation_file = File{'h'}, .disambiguation_rank = Rank{4}}, moves, position.board());
}

TEST_CASE("Game.SAN.Generator.Castling Moves", "[san]") {
    const Position position_w{FenString{"r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1"}};
    const auto white_moves = position_w.all_legal_moves();
    const Position position_b{FenString{"r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1"}};
    const auto black_moves = position_b.all_legal_moves();

    check_san_move(
        Move::castling_move(Square::E1, Square::C1), SANMove{.san_string{"O-O-O"}, .moving_piece = Piece::WhiteKing, .target_square = Square::C1}, white_moves, position_w.board()
    );
    check_san_move(
        Move::castling_move(Square::E8, Square::C8), SANMove{.san_string{"O-O-O"}, .moving_piece = Piece::BlackKing, .target_square = Square::C8}, black_moves, position_b.board()
    );
    check_san_move(
        Move::castling_move(Square::E1, Square::G1), SANMove{.san_string{"O-O"}, .moving_piece = Piece::WhiteKing, .target_square = Square::G1}, white_moves, position_w.board()
    );
    check_san_move(
        Move::castling_move(Square::E8, Square::G8), SANMove{.san_string{"O-O"}, .moving_piece = Piece::BlackKing, .target_square = Square::G8}, black_moves, position_b.board()
    );
}

TEST_CASE("Game.SAN.Generator.Castling from Position", "[san]") {
    const auto position = Position{FenString{"rnb1k2r/ppp3pp/3p4/4q3/7P/2N2K2/PPP1P1P1/R2Q1BNR b kq - 0 1"}};
    const auto all_moves = position.all_legal_moves();

    check_san_move(
        Move::castling_move(Square::E8, Square::G8, CastlingDirection::KingsideCastling),
        SANMove{.san_string{"O-O"}, .moving_piece = Piece::BlackKing, .target_square = Square::G8}, all_moves, position.board()
    );
}

TEST_CASE("Game.SAN.Generator.Invalid Move", "[san]") {
    Position position{FenString{"1k3q2/pp6/2n3n1/8/1B4P1/5rN1/2N5/R1K2Q2 w - - 0 1"}};
    const auto white_moves = position.all_legal_moves();
    position.make_move(Move::general_move(Square::A1, Square::B1));
    const auto black_moves = position.all_legal_moves();

    CHECK(  // no piece at start square; no bishop can move there
        generate_san_move(Move::general_move(Square::D3, Square::F5), white_moves, position.board()) == std::nullopt
    );
    CHECK(generate_san_move(Move::general_move(Square::F6, Square::C3), white_moves, position.board()) == std::nullopt); // no bishop at start square
    CHECK(generate_san_move(Move::general_move(Square::B4, Square::D7), white_moves, position.board()) == std::nullopt); // bishop cannot move there
    CHECK(generate_san_move(Move::general_move(Square::C2, Square::E4), white_moves, position.board()) == std::nullopt); // only other knight can move there
    CHECK(generate_san_move(Move::general_move(Square::G3, Square::E5), white_moves, position.board()) == std::nullopt); // no knight can move there
}
