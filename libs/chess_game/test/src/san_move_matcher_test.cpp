/* ************************************************************************** *
 * Chess Game                                                                 *
 * Representation of a single game of chess                                   *
 * ************************************************************************** */

#include "chess_game/san.h"
#include <catch2/catch_all.hpp>
#include <catch2/internal/catch_string_manip.hpp>

#include "chess_core/move.h"
#include "chess_core/position.h"

using namespace chess_game;
using namespace chess_core;

namespace {

auto check_single_move(const std::string &san_str, Color side_to_move, const FullMoveList &moves, const FullMove &expected_move) -> void {
    const auto expected_san_move = parse_san(san_str, side_to_move);
    CAPTURE(san_str);
    REQUIRE(expected_san_move.has_value());
    const auto matched_moves = match_move(*expected_san_move, moves);
    CHECK(matched_moves.size() == 1);
    CHECK(move_list_contains(matched_moves, expected_move));
}

} // namespace

TEST_CASE("Game.SAN.Move Matcher.Move.Simple", "[san][move_matcher]") {
    CHECK(san_move_matches(
        SANMove{.san_string = "e4", .moving_piece = Piece::WhitePawn, .target_square = Square::E4},
        FullMove{.source = Square::E2, .target = Square::E4, .moving_piece = Piece::WhitePawn}
    ));
    CHECK_FALSE(san_move_matches(
        SANMove{.san_string = "e4", .moving_piece = Piece::WhitePawn, .target_square = Square::E4},
        FullMove{.source = Square::E2, .target = Square::E4, .moving_piece = Piece::WhiteBishop}
    ));
    CHECK_FALSE(san_move_matches(
        SANMove{.san_string = "e4", .moving_piece = Piece::WhitePawn, .target_square = Square::E4},
        FullMove{.source = Square::E2, .target = Square::E3, .moving_piece = Piece::WhitePawn}
    ));
    CHECK(san_move_matches(
        SANMove{.san_string = "Qf3", .moving_piece = Piece::WhiteQueen, .target_square = Square::F3},
        FullMove{.source = Square::D1, .target = Square::F3, .moving_piece = Piece::WhiteQueen}
    ));
    CHECK_FALSE(san_move_matches(
        SANMove{.san_string = "Qf3", .moving_piece = Piece::WhiteQueen, .target_square = Square::F3},
        FullMove{.source = Square::D1, .target = Square::F3, .moving_piece = Piece::WhiteKnight}
    ));
    CHECK_FALSE(san_move_matches(
        SANMove{.san_string = "Qf3", .moving_piece = Piece::WhiteQueen, .target_square = Square::F3},
        FullMove{.source = Square::D1, .target = Square::F4, .moving_piece = Piece::WhiteQueen}
    ));
    CHECK_FALSE(san_move_matches(
        SANMove{.san_string = "Qf3", .moving_piece = Piece::WhiteQueen, .target_square = Square::F3},
        FullMove{.source = Square::D1, .target = Square::F3, .moving_piece = Piece::BlackQueen}
    ));
    CHECK(san_move_matches(
        SANMove{.san_string = "Nce5", .moving_piece = Piece::WhiteKnight, .target_square = Square::E5},
        FullMove{.source = Square::C4, .target = Square::E5, .moving_piece = Piece::WhiteKnight}
    ));
    CHECK_FALSE(san_move_matches(
        SANMove{.san_string = "Nce5", .moving_piece = Piece::WhiteKnight, .target_square = Square::E5},
        FullMove{.source = Square::D3, .target = Square::E6, .moving_piece = Piece::WhiteKnight}
    ));
    CHECK(san_move_matches(
        SANMove{.san_string = "R2e4", .moving_piece = Piece::WhiteRook, .target_square = Square::E4, .disambiguation_rank = Rank{1}},
        FullMove{.source = Square::E2, .target = Square::E4, .moving_piece = Piece::WhiteRook}
    ));
    CHECK_FALSE(san_move_matches(
        SANMove{.san_string = "R2e4", .moving_piece = Piece::WhiteRook, .target_square = Square::E4, .disambiguation_rank = Rank{1}},
        FullMove{.source = Square::E8, .target = Square::E4, .moving_piece = Piece::WhiteRook}
    ));
}

TEST_CASE("Game.SAN.Move Matcher.Move.Capture", "[san][move_matcher]") {
    CHECK(san_move_matches(
        SANMove{.san_string = "Qxg4", .moving_piece = Piece::WhiteQueen, .target_square = Square::G4, .capturing = true},
        FullMove{.source = Square::D1, .target = Square::G4, .moving_piece = Piece::WhiteQueen, .captured_piece = Piece::BlackQueen}
    ));
    CHECK_FALSE(san_move_matches(
        SANMove{.san_string = "Qxg4", .moving_piece = Piece::WhiteQueen, .target_square = Square::G4, .capturing = true},
        FullMove{.source = Square::D1, .target = Square::G4, .moving_piece = Piece::WhiteQueen}
    ));
}

TEST_CASE("Game.SAN.Move Matcher.Move.Promotion", "[san][move_matcher]") {
    CHECK(san_move_matches(
        SANMove{.san_string = "c8=Q", .moving_piece = Piece::WhitePawn, .target_square = Square::C8, .promotion = Piece::WhiteQueen},
        FullMove{.source = Square::C7, .target = Square::C8, .moving_piece = Piece::WhitePawn, .promoted_piece = Piece::WhiteQueen}
    ));
}

TEST_CASE("Game.SAN.Move Matcher.List.Unambiguous Moves", "[san][move_matcher]") {
    const FullMoveList moves{
        FullMove{.source = Square::A1, .target = Square::A5, .moving_piece = Piece::WhiteRook},   // Ra5
        FullMove{.source = Square::C4, .target = Square::E3, .moving_piece = Piece::BlackKnight}, // Ne3
        FullMove{.source = Square::B7, .target = Square::F3, .moving_piece = Piece::BlackBishop}, // Bf3
        FullMove{.source = Square::G5, .target = Square::F3, .moving_piece = Piece::BlackKnight}, // Nf3
    };

    const auto moves1 = match_move(SANMove{.san_string = "Ra5", .moving_piece = Piece::WhiteRook, .target_square = Square::A5}, moves);
    CHECK(moves1.size() == 1);
    CHECK(move_list_contains(moves1, FullMove{.source = Square::A1, .target = Square::A5, .moving_piece = Piece::WhiteRook}));

    const auto moves2 = match_move(SANMove{.san_string = "Ne3", .moving_piece = Piece::BlackKnight, .target_square = Square::E3}, moves);
    CHECK(moves2.size() == 1);
    CHECK(move_list_contains(moves2, FullMove{.source = Square::C4, .target = Square::E3, .moving_piece = Piece::BlackKnight}));

    const auto moves3 = match_move(SANMove{.san_string = "Bf3", .moving_piece = Piece::BlackBishop, .target_square = Square::F3}, moves);
    CHECK(moves3.size() == 1);
    CHECK(move_list_contains(moves3, FullMove{.source = Square::B7, .target = Square::F3, .moving_piece = Piece::BlackBishop}));

    const auto moves4 = match_move(SANMove{.san_string = "Nf3", .moving_piece = Piece::BlackKnight, .target_square = Square::F3}, moves);
    CHECK(moves4.size() == 1);
    CHECK(move_list_contains(moves4, FullMove{.source = Square::G5, .target = Square::F3, .moving_piece = Piece::BlackKnight}));
}

TEST_CASE("Game.SAN.Move Matcher.List.Disambiguations", "[san][move_matcher]") {
    const FullMoveList moves{
        FullMove{.source = Square::B4, .target = Square::D5, .moving_piece = Piece::WhiteKnight}, // Nbd5
        FullMove{.source = Square::E3, .target = Square::D5, .moving_piece = Piece::WhiteKnight}, // Ned5
        FullMove{.source = Square::F2, .target = Square::F4, .moving_piece = Piece::BlackRook},   // R2f4
        FullMove{.source = Square::F6, .target = Square::F4, .moving_piece = Piece::BlackRook},   // R6f4
    };

    const auto moves1_1 = match_move(SANMove{.san_string = "Nd5", .moving_piece = Piece::WhiteKnight, .target_square = Square::D5}, moves);
    CHECK(moves1_1.size() == 2);
    CHECK(move_list_contains(moves1_1, FullMove{.source = Square::B4, .target = Square::D5, .moving_piece = Piece::WhiteKnight}));
    CHECK(move_list_contains(moves1_1, FullMove{.source = Square::E3, .target = Square::D5, .moving_piece = Piece::WhiteKnight}));

    const auto moves1_2 = match_move(SANMove{.san_string = "Nbd5", .moving_piece = Piece::WhiteKnight, .target_square = Square::D5, .disambiguation_file = File{'b'}}, moves);
    CHECK(moves1_2.size() == 1);
    CHECK(move_list_contains(moves1_2, FullMove{.source = Square::B4, .target = Square::D5, .moving_piece = Piece::WhiteKnight}));

    const auto moves1_3 = match_move(SANMove{.san_string = "Ned5", .moving_piece = Piece::WhiteKnight, .target_square = Square::D5, .disambiguation_file = File{'e'}}, moves);
    CHECK(moves1_3.size() == 1);
    CHECK(move_list_contains(moves1_3, FullMove{.source = Square::E3, .target = Square::D5, .moving_piece = Piece::WhiteKnight}));

    const auto moves2_1 = match_move(SANMove{.san_string = "Rf4", .moving_piece = Piece::BlackRook, .target_square = Square::F4}, moves);
    CHECK(moves2_1.size() == 2);
    CHECK(move_list_contains(moves2_1, FullMove{.source = Square::F2, .target = Square::F4, .moving_piece = Piece::BlackRook}));
    CHECK(move_list_contains(moves2_1, FullMove{.source = Square::F6, .target = Square::F4, .moving_piece = Piece::BlackRook}));

    const auto moves2_2 = match_move(SANMove{.san_string = "R2f4", .moving_piece = Piece::BlackRook, .target_square = Square::F4, .disambiguation_rank = Rank{1}}, moves);
    CHECK(moves2_2.size() == 1);
    CHECK(move_list_contains(moves2_2, FullMove{.source = Square::F2, .target = Square::F4, .moving_piece = Piece::BlackRook}));

    const auto moves2_3 = match_move(SANMove{.san_string = "R6f4", .moving_piece = Piece::BlackRook, .target_square = Square::F4, .disambiguation_rank = Rank{5}}, moves);
    CHECK(moves2_3.size() == 1);
    CHECK(move_list_contains(moves2_3, FullMove{.source = Square::F6, .target = Square::F4, .moving_piece = Piece::BlackRook}));
}

TEST_CASE("Game.SAN.Move Matcher.List.Capture", "[san][move_matcher]") {
    const FullMoveList moves{
        FullMove{.source = Square::C1, .target = Square::G5, .moving_piece = Piece::WhiteBishop, .captured_piece = Piece::BlackQueen}, // Bxg5
        FullMove{.source = Square::E5, .target = Square::C4, .moving_piece = Piece::BlackKnight, .captured_piece = Piece::WhitePawn},  // Nxc4
        FullMove{.source = Square::E3, .target = Square::C4, .moving_piece = Piece::BlackKnight},                                      // Nc4
    };

    const auto moves1 = match_move(SANMove{.san_string = "Bxg5", .moving_piece = Piece::WhiteBishop, .target_square = Square::G5, .capturing = true}, moves);
    CHECK(moves1.size() == 1);
    CHECK(move_list_contains(moves1, FullMove{.source = Square::C1, .target = Square::G5, .moving_piece = Piece::WhiteBishop, .captured_piece = Piece::BlackQueen}));

    const auto moves2 = match_move(SANMove{.san_string = "Nxc4", .moving_piece = Piece::BlackKnight, .target_square = Square::C4, .capturing = true}, moves);
    CHECK(moves2.size() == 1);
    CHECK(move_list_contains(moves2, FullMove{.source = Square::E5, .target = Square::C4, .moving_piece = Piece::BlackKnight, .captured_piece = Piece::WhitePawn}));
}

TEST_CASE("Game.SAN.Move Matcher.List.Promotion", "[san][move_matcher]") {
    const FullMoveList moves{
        FullMove{.source = Square::E7, .target = Square::E8, .moving_piece = Piece::WhitePawn, .promoted_piece = Piece::WhiteQueen},                                      // e8=Q
        FullMove{.source = Square::C2, .target = Square::C1, .moving_piece = Piece::BlackPawn, .promoted_piece = Piece::BlackKnight},                                     // c1=N
        FullMove{.source = Square::E2, .target = Square::D1, .moving_piece = Piece::BlackPawn, .captured_piece = Piece::BlackRook, .promoted_piece = Piece::WhiteBishop}, // exd1=B
        FullMove{.source = Square::A7, .target = Square::B8, .moving_piece = Piece::WhitePawn, .captured_piece = Piece::BlackQueen, .promoted_piece = Piece::WhiteRook},  // axb8=R
        FullMove{.source = Square::C7, .target = Square::C8, .moving_piece = Piece::WhitePawn, .promoted_piece = Piece::WhiteQueen},                                      // c8=Q
    };

    const auto moves1 = match_move(SANMove{.san_string = "e8=Q", .moving_piece = Piece::WhitePawn, .target_square = Square::E8, .promotion = Piece::WhiteQueen}, moves);
    CHECK(moves1.size() == 1);
    CHECK(move_list_contains(moves1, FullMove{.source = Square::E7, .target = Square::E8, .moving_piece = Piece::WhitePawn, .promoted_piece = Piece::WhiteQueen}));

    const auto moves2 = match_move(SANMove{.san_string = "e8=Q", .moving_piece = Piece::WhitePawn, .target_square = Square::E8, .promotion = Piece::WhiteBishop}, moves);
    CHECK(moves2.empty());

    const auto moves3 = match_move(SANMove{.san_string = "c1=N", .moving_piece = Piece::BlackPawn, .target_square = Square::C1, .promotion = Piece::BlackKnight}, moves);
    CHECK(moves3.size() == 1);
    CHECK(move_list_contains(moves3, FullMove{.source = Square::C2, .target = Square::C1, .moving_piece = Piece::BlackPawn, .promoted_piece = Piece::BlackKnight}));

    const auto moves4 = match_move(
        SANMove{
            .san_string = "exd1=B",
            .moving_piece = Piece::BlackPawn,
            .target_square = Square::D1,
            .capturing = true,
            .promotion = Piece::WhiteBishop,
            .disambiguation_file = File{'e'},
        },
        moves
    );
    CHECK(moves4.size() == 1);
    CHECK(move_list_contains(
        moves4, FullMove{.source = Square::E2, .target = Square::D1, .moving_piece = Piece::BlackPawn, .captured_piece = Piece::BlackRook, .promoted_piece = Piece::WhiteBishop}
    ));

    const auto moves5 = match_move(
        SANMove{
            .san_string = "axb8=R",
            .moving_piece = Piece::WhitePawn,
            .target_square = Square::B8,
            .capturing = true,
            .promotion = Piece::WhiteRook,
            .disambiguation_file = File{'a'},
        },
        moves
    );
    CHECK(moves5.size() == 1);
    CHECK(move_list_contains(
        moves5, FullMove{.source = Square::A7, .target = Square::B8, .moving_piece = Piece::WhitePawn, .captured_piece = Piece::BlackQueen, .promoted_piece = Piece::WhiteRook}
    ));

    const auto moves6 = match_move(SANMove{.san_string = "axb8", .moving_piece = Piece::WhitePawn, .target_square = Square::B8, .capturing = true}, moves);
    CHECK(moves6.empty());

    const auto moves7 = match_move(SANMove{.san_string = "c8=Q", .moving_piece = Piece::WhitePawn, .target_square = Square::C8, .promotion = Piece::WhiteQueen}, moves);
    CHECK(moves7.size() == 1);
    CHECK(move_list_contains(moves7, FullMove{.source = Square::C7, .target = Square::C8, .moving_piece = Piece::WhitePawn, .promoted_piece = Piece::WhiteQueen}));
}

TEST_CASE("Game.SAN.Move Matcher.Position.White", "[san][move_matcher]") {
    const Position position_w{FenString{"3r4/ppP4k/1q2Np1r/b4Np1/1RP1B1nP/3n3P/P4B2/1KR5 w - - 0 1"}};

    const auto white_moves = position_w.all_legal_moves();
    const auto full_white_moves = full_move_list(white_moves, position_w.board());
    CHECK(white_moves.size() == 55);
    check_single_move("a3", Color::White, full_white_moves, FullMove{.source = Square::A2, .target = Square::A3, .moving_piece = Piece::WhitePawn});
    check_single_move("a4", Color::White, full_white_moves, FullMove{.source = Square::A2, .target = Square::A4, .moving_piece = Piece::WhitePawn});
    check_single_move(
        "Rxb6", Color::White, full_white_moves, FullMove{.source = Square::B4, .target = Square::B6, .moving_piece = Piece::WhiteRook, .captured_piece = Piece::BlackQueen}
    );
    check_single_move("Rb5", Color::White, full_white_moves, FullMove{.source = Square::B4, .target = Square::B5, .moving_piece = Piece::WhiteRook});
    check_single_move("Rb3", Color::White, full_white_moves, FullMove{.source = Square::B4, .target = Square::B3, .moving_piece = Piece::WhiteRook});
    check_single_move("Rb2", Color::White, full_white_moves, FullMove{.source = Square::B4, .target = Square::B2, .moving_piece = Piece::WhiteRook});
    check_single_move("Ka1", Color::White, full_white_moves, FullMove{.source = Square::B1, .target = Square::A1, .moving_piece = Piece::WhiteKing});
    check_single_move("Kc2", Color::White, full_white_moves, FullMove{.source = Square::B1, .target = Square::C2, .moving_piece = Piece::WhiteKing});
    check_single_move(
        "c8=Q", Color::White, full_white_moves, FullMove{.source = Square::C7, .target = Square::C8, .moving_piece = Piece::WhitePawn, .promoted_piece = Piece::WhiteQueen}
    );
    check_single_move(
        "cxd8=B", Color::White, full_white_moves,
        FullMove{.source = Square::C7, .target = Square::D8, .moving_piece = Piece::WhitePawn, .captured_piece = Piece::BlackRook, .promoted_piece = Piece::WhiteBishop}
    );
    check_single_move("c5", Color::White, full_white_moves, FullMove{.source = Square::C4, .target = Square::C5, .moving_piece = Piece::WhitePawn});
    check_single_move("Rd1", Color::White, full_white_moves, FullMove{.source = Square::C1, .target = Square::D1, .moving_piece = Piece::WhiteRook});
    check_single_move("Re1", Color::White, full_white_moves, FullMove{.source = Square::C1, .target = Square::E1, .moving_piece = Piece::WhiteRook});
    check_single_move("Rf1", Color::White, full_white_moves, FullMove{.source = Square::C1, .target = Square::F1, .moving_piece = Piece::WhiteRook});
    check_single_move("Rg1", Color::White, full_white_moves, FullMove{.source = Square::C1, .target = Square::G1, .moving_piece = Piece::WhiteRook});
    check_single_move("Rh1", Color::White, full_white_moves, FullMove{.source = Square::C1, .target = Square::H1, .moving_piece = Piece::WhiteRook});
    check_single_move("Rc2", Color::White, full_white_moves, FullMove{.source = Square::C1, .target = Square::C2, .moving_piece = Piece::WhiteRook});
    check_single_move("Rc3", Color::White, full_white_moves, FullMove{.source = Square::C1, .target = Square::C3, .moving_piece = Piece::WhiteRook});
    check_single_move(
        "Nxd8", Color::White, full_white_moves, FullMove{.source = Square::E6, .target = Square::D8, .moving_piece = Piece::WhiteKnight, .captured_piece = Piece::BlackRook}
    );
    check_single_move("Nc5", Color::White, full_white_moves, FullMove{.source = Square::E6, .target = Square::C5, .moving_piece = Piece::WhiteKnight});
    check_single_move("Ned4", Color::White, full_white_moves, FullMove{.source = Square::E6, .target = Square::D4, .moving_piece = Piece::WhiteKnight});
    check_single_move("Nf4", Color::White, full_white_moves, FullMove{.source = Square::E6, .target = Square::F4, .moving_piece = Piece::WhiteKnight});
    check_single_move(
        "Nxg5+", Color::White, full_white_moves, FullMove{.source = Square::E6, .target = Square::G5, .moving_piece = Piece::WhiteKnight, .captured_piece = Piece::BlackPawn}
    );
    check_single_move("Neg7", Color::White, full_white_moves, FullMove{.source = Square::E6, .target = Square::G7, .moving_piece = Piece::WhiteKnight});
    check_single_move("Nf8+", Color::White, full_white_moves, FullMove{.source = Square::E6, .target = Square::F8, .moving_piece = Piece::WhiteKnight});
    check_single_move(
        "Bxb7", Color::White, full_white_moves, FullMove{.source = Square::E4, .target = Square::B7, .moving_piece = Piece::WhiteBishop, .captured_piece = Piece::BlackPawn}
    );
    check_single_move("Bc6", Color::White, full_white_moves, FullMove{.source = Square::E4, .target = Square::C6, .moving_piece = Piece::WhiteBishop});
    check_single_move("Bd5", Color::White, full_white_moves, FullMove{.source = Square::E4, .target = Square::D5, .moving_piece = Piece::WhiteBishop});
    check_single_move("Bf3", Color::White, full_white_moves, FullMove{.source = Square::E4, .target = Square::F3, .moving_piece = Piece::WhiteBishop});
    check_single_move("Bg2", Color::White, full_white_moves, FullMove{.source = Square::E4, .target = Square::G2, .moving_piece = Piece::WhiteBishop});
    check_single_move("Bh1", Color::White, full_white_moves, FullMove{.source = Square::E4, .target = Square::H1, .moving_piece = Piece::WhiteBishop});
    check_single_move(
        "Bxd3", Color::White, full_white_moves, FullMove{.source = Square::E4, .target = Square::D3, .moving_piece = Piece::WhiteBishop, .captured_piece = Piece::BlackKnight}
    );
    check_single_move("Ne7", Color::White, full_white_moves, FullMove{.source = Square::F5, .target = Square::E7, .moving_piece = Piece::WhiteKnight});
    check_single_move("Nd6", Color::White, full_white_moves, FullMove{.source = Square::F5, .target = Square::D6, .moving_piece = Piece::WhiteKnight});
    check_single_move("Nfd4", Color::White, full_white_moves, FullMove{.source = Square::F5, .target = Square::D4, .moving_piece = Piece::WhiteKnight});
    check_single_move("Ne3", Color::White, full_white_moves, FullMove{.source = Square::F5, .target = Square::E3, .moving_piece = Piece::WhiteKnight});
    check_single_move("Ng3", Color::White, full_white_moves, FullMove{.source = Square::F5, .target = Square::G3, .moving_piece = Piece::WhiteKnight});
    check_single_move(
        "Nxh6", Color::White, full_white_moves, FullMove{.source = Square::F5, .target = Square::H6, .moving_piece = Piece::WhiteKnight, .captured_piece = Piece::BlackRook}
    );
    check_single_move("Nfg7", Color::White, full_white_moves, FullMove{.source = Square::F5, .target = Square::G7, .moving_piece = Piece::WhiteKnight});
    check_single_move(
        "Bxb6", Color::White, full_white_moves, FullMove{.source = Square::F2, .target = Square::B6, .moving_piece = Piece::WhiteBishop, .captured_piece = Piece::BlackQueen}
    );
    check_single_move("Bc5", Color::White, full_white_moves, FullMove{.source = Square::F2, .target = Square::C5, .moving_piece = Piece::WhiteBishop});
    check_single_move("Bd4", Color::White, full_white_moves, FullMove{.source = Square::F2, .target = Square::D4, .moving_piece = Piece::WhiteBishop});
    check_single_move("Be3", Color::White, full_white_moves, FullMove{.source = Square::F2, .target = Square::E3, .moving_piece = Piece::WhiteBishop});
    check_single_move("Bg1", Color::White, full_white_moves, FullMove{.source = Square::F2, .target = Square::G1, .moving_piece = Piece::WhiteBishop});
    check_single_move("Be1", Color::White, full_white_moves, FullMove{.source = Square::F2, .target = Square::E1, .moving_piece = Piece::WhiteBishop});
    check_single_move("Bg3", Color::White, full_white_moves, FullMove{.source = Square::F2, .target = Square::G3, .moving_piece = Piece::WhiteBishop});
    check_single_move(
        "hxg5", Color::White, full_white_moves, FullMove{.source = Square::H4, .target = Square::G5, .moving_piece = Piece::WhitePawn, .captured_piece = Piece::BlackPawn}
    );
    check_single_move("h5", Color::White, full_white_moves, FullMove{.source = Square::H4, .target = Square::H5, .moving_piece = Piece::WhitePawn});
    check_single_move(
        "hxg4", Color::White, full_white_moves, FullMove{.source = Square::H3, .target = Square::G4, .moving_piece = Piece::WhitePawn, .captured_piece = Piece::BlackKnight}
    );
}

TEST_CASE("Game.SAN.Move Matcher.Position.Black", "[san][move_matcher]") {
    const Position position_b{FenString{"3r4/ppP4k/1q2Np1r/b4Np1/1RP1B1nP/3n3P/P4B2/1KR5 b - - 0 1"}};
    const auto black_moves = position_b.all_legal_moves();
    const auto full_black_moves = full_move_list(black_moves, position_b.board());
    CHECK(black_moves.size() == 43);
    check_single_move(
        "Bxb4", Color::Black, full_black_moves, FullMove{.source = Square::A5, .target = Square::B4, .moving_piece = Piece::BlackBishop, .captured_piece = Piece::WhiteRook}
    );
    check_single_move("a6", Color::Black, full_black_moves, FullMove{.source = Square::A7, .target = Square::A6, .moving_piece = Piece::BlackPawn});
    check_single_move(
        "Qxb4", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::B4, .moving_piece = Piece::BlackQueen, .captured_piece = Piece::WhiteRook}
    );
    check_single_move("Qb5", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::B5, .moving_piece = Piece::BlackQueen});
    check_single_move("Qa6", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::A6, .moving_piece = Piece::BlackQueen});
    check_single_move(
        "Qxc7", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::C7, .moving_piece = Piece::BlackQueen, .captured_piece = Piece::WhitePawn}
    );
    check_single_move("Qc5", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::C5, .moving_piece = Piece::BlackQueen});
    check_single_move("Qd4", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::D4, .moving_piece = Piece::BlackQueen});
    check_single_move("Qe3", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::E3, .moving_piece = Piece::BlackQueen});
    check_single_move(
        "Qxf2", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::F2, .moving_piece = Piece::BlackQueen, .captured_piece = Piece::WhiteBishop}
    );
    check_single_move("Qc6", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::C6, .moving_piece = Piece::BlackQueen});
    check_single_move("Qd6", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::D6, .moving_piece = Piece::BlackQueen});
    check_single_move(
        "Qxe6", Color::Black, full_black_moves, FullMove{.source = Square::B6, .target = Square::E6, .moving_piece = Piece::BlackQueen, .captured_piece = Piece::WhiteKnight}
    );
    check_single_move(
        "Nxc1", Color::Black, full_black_moves, FullMove{.source = Square::D3, .target = Square::C1, .moving_piece = Piece::BlackKnight, .captured_piece = Piece::WhiteRook}
    );
    check_single_move(
        "Nxb4", Color::Black, full_black_moves, FullMove{.source = Square::D3, .target = Square::B4, .moving_piece = Piece::BlackKnight, .captured_piece = Piece::WhiteRook}
    );
    check_single_move("Nc5", Color::Black, full_black_moves, FullMove{.source = Square::D3, .target = Square::C5, .moving_piece = Piece::BlackKnight});
    check_single_move("Nde5", Color::Black, full_black_moves, FullMove{.source = Square::D3, .target = Square::E5, .moving_piece = Piece::BlackKnight});
    check_single_move("Nf4", Color::Black, full_black_moves, FullMove{.source = Square::D3, .target = Square::F4, .moving_piece = Piece::BlackKnight});
    check_single_move(
        "Ndxf2", Color::Black, full_black_moves, FullMove{.source = Square::D3, .target = Square::F2, .moving_piece = Piece::BlackKnight, .captured_piece = Piece::WhiteBishop}
    );
    check_single_move("Ne1", Color::Black, full_black_moves, FullMove{.source = Square::D3, .target = Square::E1, .moving_piece = Piece::BlackKnight});
    check_single_move("Nb2", Color::Black, full_black_moves, FullMove{.source = Square::D3, .target = Square::B2, .moving_piece = Piece::BlackKnight});
    check_single_move("Ra8", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::A8, .moving_piece = Piece::BlackRook});
    check_single_move("Rb8", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::B8, .moving_piece = Piece::BlackRook});
    check_single_move("Rc8", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::C8, .moving_piece = Piece::BlackRook});
    check_single_move("Re8", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::E8, .moving_piece = Piece::BlackRook});
    check_single_move("Rf8", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::F8, .moving_piece = Piece::BlackRook});
    check_single_move("Rg8", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::G8, .moving_piece = Piece::BlackRook});
    check_single_move("Rh8", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::H8, .moving_piece = Piece::BlackRook});
    check_single_move("Rd7", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::D7, .moving_piece = Piece::BlackRook});
    check_single_move("Rd6", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::D6, .moving_piece = Piece::BlackRook});
    check_single_move("Rd5", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::D5, .moving_piece = Piece::BlackRook});
    check_single_move("Rd4", Color::Black, full_black_moves, FullMove{.source = Square::D8, .target = Square::D4, .moving_piece = Piece::BlackRook});
    check_single_move("Nge5", Color::Black, full_black_moves, FullMove{.source = Square::G4, .target = Square::E5, .moving_piece = Piece::BlackKnight});
    check_single_move("Ne3", Color::Black, full_black_moves, FullMove{.source = Square::G4, .target = Square::E3, .moving_piece = Piece::BlackKnight});
    check_single_move("Nh2", Color::Black, full_black_moves, FullMove{.source = Square::G4, .target = Square::H2, .moving_piece = Piece::BlackKnight});
    check_single_move(
        "Ngxf2", Color::Black, full_black_moves, FullMove{.source = Square::G4, .target = Square::F2, .moving_piece = Piece::BlackKnight, .captured_piece = Piece::WhiteBishop}
    );
    check_single_move(
        "gxh4", Color::Black, full_black_moves, FullMove{.source = Square::G5, .target = Square::H4, .moving_piece = Piece::BlackPawn, .captured_piece = Piece::WhitePawn}
    );
    check_single_move("Rg6", Color::Black, full_black_moves, FullMove{.source = Square::H6, .target = Square::G6, .moving_piece = Piece::BlackRook});
    check_single_move(
        "Rxh4", Color::Black, full_black_moves, FullMove{.source = Square::H6, .target = Square::H4, .moving_piece = Piece::BlackRook, .captured_piece = Piece::WhitePawn}
    );
    check_single_move("Rh5", Color::Black, full_black_moves, FullMove{.source = Square::H6, .target = Square::H5, .moving_piece = Piece::BlackRook});
    check_single_move("Kg6", Color::Black, full_black_moves, FullMove{.source = Square::H7, .target = Square::G6, .moving_piece = Piece::BlackKing});
    check_single_move("Kg8", Color::Black, full_black_moves, FullMove{.source = Square::H7, .target = Square::G8, .moving_piece = Piece::BlackKing});
    check_single_move("Kh8", Color::Black, full_black_moves, FullMove{.source = Square::H7, .target = Square::H8, .moving_piece = Piece::BlackKing});
}

TEST_CASE("Game.SAN.Move Matcher.Position.Disambiguation", "[san][move_matcher]") {
    const Position position{FenString{"3r1rk1/1p1bqp2/p1pR1p1p/8/4P3/P4B2/1PP1QPP1/3R3K w - - 0 22"}};
    const auto white_moves = position.all_legal_moves();
    const auto full_white_moves = full_move_list(white_moves, position.board());
    check_single_move("Rd1d2", Color::White, full_white_moves, FullMove{.source = Square::D1, .target = Square::D2, .moving_piece = Piece::WhiteRook});
}
