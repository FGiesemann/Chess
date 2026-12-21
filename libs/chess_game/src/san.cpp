/* ************************************************************************** *
 * Chess Game                                                                 *
 * Representation of a single game of chess                                   *
 * ************************************************************************** */

#include "chess_game/san.h"

#include "chess_core/bitboard.h"
#include "chess_core/piece.h"

#include <ranges>
#include <set>
#include <sstream>
#include <string_view>

namespace chess_game {

namespace {

enum class TokenType {
    PieceType,
    File,
    Rank,
    Capturing,
    Check,
    Checkmate,
    Promotion,
    SuffixAnnotation,
    Invalid,
};

struct SANToken {
    TokenType type{TokenType::Invalid};
    std::string_view value;
};

auto get_token(std::string_view san_str) -> SANToken {
    if (san_str.empty()) {
        return {.type = TokenType::Invalid, .value = ""};
    }
    char character = san_str[0];
    switch (character) {
    case 'P':
    case 'R':
    case 'N':
    case 'B':
    case 'Q':
    case 'K':
        return {.type = TokenType::PieceType, .value = san_str.substr(0, 1)};
    case 'a':
    case 'b':
    case 'c':
    case 'd':
    case 'e':
    case 'f':
    case 'g':
    case 'h':
        return {.type = TokenType::File, .value = san_str.substr(0, 1)};
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
        return {.type = TokenType::Rank, .value = san_str.substr(0, 1)};
    case 'x':
        return {.type = TokenType::Capturing, .value = ""};
    case '+':
        return {.type = TokenType::Check, .value = ""};
    case '#':
        return {.type = TokenType::Checkmate, .value = ""};
    case '=':
        return {.type = TokenType::Promotion, .value = ""};
    case '!':
    case '?': {
        if (san_str.size() < 2) {
            return {.type = TokenType::SuffixAnnotation, .value = san_str.substr(0, 1)};
        }
        if (san_str[1] == '!' || san_str[1] == '?') {
            return {.type = TokenType::SuffixAnnotation, .value = san_str.substr(0, 2)};
        }
        return {.type = TokenType::SuffixAnnotation, .value = san_str.substr(0, 2)};
    }
    default:
        return {.type = TokenType::Invalid, .value = ""};
    }
}

auto extract_rank(std::string_view str) -> chess_core::Rank {
    return chess_core::Rank{str[0] - '1'};
}

auto get_suffix_annotation(std::string_view str) -> std::expected<SuffixAnnotation, SANParserError> {
    if (str == "!") {
        return SuffixAnnotation::GoodMove;
    }
    if (str == "!!") {
        return SuffixAnnotation::VeryGoodMove;
    }
    if (str == "?") {
        return SuffixAnnotation::PoorMove;
    }
    if (str == "??") {
        return SuffixAnnotation::VeryPoorMove;
    }
    if (str == "!?") {
        return SuffixAnnotation::SpeculativeMove;
    }
    if (str == "?!") {
        return SuffixAnnotation::QuestionableMove;
    }
    return std::unexpected(SANParserError{.error_type = SANParserErrorType::InvalidSuffixAnnotation, .san = std::string{str}});
}

auto parse_suffixes(const std::string &san, SANMove &move, std::string_view &san_str, SANToken &token) -> std::optional<SANParserError> {
    if (token.type == TokenType::Check) {
        move.check_state = chess_core::CheckState::Check;
        san_str = san_str.substr(1);
        token = get_token(san_str);
    }
    if (token.type == TokenType::Checkmate) {
        if (move.check_state != chess_core::CheckState::None) {
            return SANParserError{.error_type = SANParserErrorType::CheckAndCheckmate, .san = san};
        }
        move.check_state = chess_core::CheckState::Checkmate;
        san_str = san_str.substr(1);
        token = get_token(san_str);
    }
    if (token.type == TokenType::Check) {
        if (move.check_state != chess_core::CheckState::None) {
            return SANParserError{.error_type = SANParserErrorType::CheckAndCheckmate, .san = san};
        }
        move.check_state = chess_core::CheckState::Check;
        san_str = san_str.substr(1);
        token = get_token(san_str);
    }
    if (token.type == TokenType::SuffixAnnotation) {
        const auto annotation = get_suffix_annotation(token.value);
        if (!annotation.has_value()) {
            return annotation.error();
        }
        move.suffix_annotation = annotation.value();
        san_str = san_str.substr(token.value.length());
    }
    return std::nullopt;
}

auto parse_promotions(const std::string &san, chess_core::Color &side_to_move, SANMove &move, std::string_view &san_str, SANToken &token) -> std::optional<SANParserError> {
    if (token.type == TokenType::Promotion) {
        san_str = san_str.substr(1);
        token = get_token(san_str);
        if (token.type != TokenType::PieceType) {
            return SANParserError{.error_type = SANParserErrorType::MissingPieceType, .san = san};
        }
        move.promotion = chess_core::Piece{chess_core::piece_type_from_char(token.value[0]), side_to_move};
        san_str = san_str.substr(1);
        token = get_token(san_str);
    }
    return std::nullopt;
}

auto parse_piece_type(chess_core::Color &side_to_move, SANMove &move, std::string_view &san_str, SANToken &token) -> void {
    if (token.type == TokenType::PieceType) {
        move.moving_piece = chess_core::Piece{chess_core::piece_type_from_char(token.value[0]), side_to_move};
        san_str = san_str.substr(1);
        token = get_token(san_str);
    } else {
        move.moving_piece = chess_core::Piece{chess_core::PieceType::Pawn, side_to_move};
    }
}

auto parse_disambiguation_chars(SANMove &move, std::string_view &san_str, SANToken &token) -> void {
    if (token.type == TokenType::File) {
        const auto next_token = get_token(san_str.substr(1));
        if (next_token.type != TokenType::Rank) {
            move.disambiguation_file = chess_core::File{token.value[0]};
            san_str = san_str.substr(1);
            token = get_token(san_str);
        } else {
            move.target_file = chess_core::File{token.value[0]};
            move.target_rank = extract_rank(next_token.value);
            move.possible_disambiguation = true;
            san_str = san_str.substr(2);
            token = get_token(san_str);
        }
    } else if (token.type == TokenType::Rank) {
        move.disambiguation_rank = extract_rank(token.value);
        san_str = san_str.substr(1);
        token = get_token(san_str);
    }
}

auto parse_capture(SANMove &move, std::string_view &san_str, SANToken &token) -> void {
    if (token.type == TokenType::Capturing) {
        move.capturing = true;
        san_str = san_str.substr(1);
        token = get_token(san_str);
        if (move.possible_disambiguation) {
            move.disambiguation_file = move.target_file;
            move.disambiguation_rank = move.target_rank;
            move.possible_disambiguation = false;
        }
    }
}

auto parse_target_square(const std::string &san, SANMove &move, std::string_view &san_str, SANToken &token) -> std::optional<SANParserError> {
    if (token.type == TokenType::File) {
        chess_core::File to_file{token.value[0]};
        const auto rank_token = get_token(san_str.substr(1));
        if (rank_token.type == TokenType::Rank) {
            if (move.possible_disambiguation) {
                move.disambiguation_file = move.target_file;
                move.disambiguation_rank = move.target_rank;
                move.possible_disambiguation = false;
            }
            move.target_square = chess_core::Square{to_file, extract_rank(rank_token.value)};
            san_str = san_str.substr(2);
            token = get_token(san_str);
        } else {
            return SANParserError{.error_type = SANParserErrorType::MissingRank, .san = san};
        }
    } else {
        if (move.possible_disambiguation) {
            move.target_square = chess_core::Square{move.target_file, move.target_rank};
            move.possible_disambiguation = false;
        } else {
            return SANParserError{.error_type = SANParserErrorType::MissingFile, .san = san};
        }
    }
    return std::nullopt;
}

const std::string long_castling{"O-O-O"};
const std::string short_castling{"O-O"};

auto parse_castling_move(const std::string &san, chess_core::Color side_to_move, SANMove &move, std::string_view san_str) -> std::optional<SANParserError> {
    move.moving_piece = chess_core::Piece{chess_core::PieceType::King, side_to_move};
    chess_core::Square target_square;
    SANToken token;
    if (san_str.starts_with(long_castling)) {
        target_square = side_to_move == chess_core::Color::White ? chess_core::Square::C1 : chess_core::Square::C8;
        san_str = san_str.substr(long_castling.length());
    } else {
        target_square = side_to_move == chess_core::Color::White ? chess_core::Square::G1 : chess_core::Square::G8;
        san_str = san_str.substr(short_castling.length());
    }
    token = get_token(san_str);
    auto suffix_err = parse_suffixes(san, move, san_str, token);
    move.target_square = target_square;
    return suffix_err;
}

auto san_move_matches_any_piece_type(const SANMove &san_move, const chess_core::FullMove &move) -> bool {
    if (san_move.target_square != move.target) {
        return false;
    }
    if ((san_move.disambiguation_file.has_value() && san_move.disambiguation_file.value() != move.source.file()) ||
        (san_move.disambiguation_rank.has_value() && san_move.disambiguation_rank.value() != move.source.rank())) {
        return false;
    }
    if ((san_move.capturing && !move.is_capture()) || (!san_move.capturing && move.is_capture())) {
        return false;
    }
    if ((move.is_promotion() && (!san_move.promotion.has_value() || move.promoted_piece != san_move.promotion.value())) ||
        (!move.is_promotion() && san_move.promotion.has_value())) {
        return false;
    }
    return true;
}

auto find_piece_moves_to_target(chess_core::Piece piece, chess_core::Square target, const chess_core::MoveList &moves, const chess_core::Bitboard &board) -> chess_core::MoveList {
    return moves | std::views::filter([&piece, &target, &board](const chess_core::Move &move) { return board.get_piece(move.source()) == piece && move.target() == target; }) |
           std::ranges::to<chess_core::MoveList>();
}

using Disambiguation = std::pair<std::optional<chess_core::File>, std::optional<chess_core::Rank>>;

auto determine_disambiguation(const chess_core::Move &move, const chess_core::MoveList &moves) -> Disambiguation {
    std::set<chess_core::File> files{};
    std::set<chess_core::Rank> ranks{};

    for (const auto &other_move : moves) {
        files.insert(other_move.source().file());
        ranks.insert(other_move.source().rank());
    }
    if (files.size() == moves.size()) {
        // all files are different
        return std::make_pair(move.source().file(), std::nullopt);
    }
    if (ranks.size() == moves.size()) {
        // all ranks are different
        return std::make_pair(std::nullopt, move.source().rank());
    }
    // full disambiguation necessary
    return std::make_pair(move.source().file(), move.source().rank());
}

} // namespace

auto convert_to_nag(SuffixAnnotation annotation) -> int {
    switch (annotation) {
    case SuffixAnnotation::GoodMove:
        return 1;
    case SuffixAnnotation::PoorMove:
        return 2;
    case SuffixAnnotation::VeryGoodMove:
        return 3;
    case SuffixAnnotation::VeryPoorMove:
        return 4;
    case SuffixAnnotation::SpeculativeMove:
        return 5;
    case SuffixAnnotation::QuestionableMove:
        return 6;
    }
    return 0;
}

auto to_string(SANParserErrorType type) -> std::string {
    switch (type) {
    case SANParserErrorType::UnexpectedToken:
        return "unexpected token";
    case SANParserErrorType::UnexpectedCharsAtEnd:
        return "unexpected characters at the end";
    case SANParserErrorType::InvalidSuffixAnnotation:
        return "invalid suffix annotation";
    case SANParserErrorType::CheckAndCheckmate:
        return "check or checkmate indicator error";
    case SANParserErrorType::MissingPieceType:
        return "missing piece type letter";
    case SANParserErrorType::MissingRank:
        return "missing rank specifier";
    case SANParserErrorType::MissingFile:
        return "missing file specifier";
    }
    return "UNKNOWN ERROR TYPE";
}

auto parse_san(const std::string &san, chess_core::Color side_to_move) -> std::expected<SANMove, SANParserError> {
    SANMove move;
    move.san_string = san;
    std::string_view san_str{san};
    if (san_str.starts_with(short_castling)) {
        const auto castling_err = parse_castling_move(san, side_to_move, move, san_str);
        if (castling_err) {
            return std::unexpected(*castling_err);
        }
        return move;
    }

    auto token = get_token(san_str);
    if (token.type == TokenType::Invalid) {
        return std::unexpected(SANParserError{.error_type = SANParserErrorType::UnexpectedToken, .san = san});
    }

    parse_piece_type(side_to_move, move, san_str, token);
    parse_disambiguation_chars(move, san_str, token);
    parse_capture(move, san_str, token);
    const auto target_square_err = parse_target_square(san, move, san_str, token);
    if (target_square_err) {
        return std::unexpected(*target_square_err);
    }
    const auto promotions_err = parse_promotions(san, side_to_move, move, san_str, token);
    if (promotions_err) {
        return std::unexpected(*promotions_err);
    }
    const auto suffixes_err = parse_suffixes(san, move, san_str, token);
    if (suffixes_err) {
        return std::unexpected(*suffixes_err);
    }

    if (!san_str.empty()) {
        return std::unexpected(SANParserError{.error_type = SANParserErrorType::UnexpectedCharsAtEnd, .san = san});
    }

    return move;
}

auto san_move_matches(const SANMove &san_move, const chess_core::FullMove &move) -> bool {
    if (san_move.moving_piece != move.moving_piece) {
        return false;
    }
    return san_move_matches_any_piece_type(san_move, move);
}

auto match_move(const SANMove &san_move, const chess_core::FullMoveList &moves) -> chess_core::FullMoveList {
    return moves | std::views::filter([&san_move](const chess_core::FullMove &move) { return san_move_matches(san_move, move); }) | std::ranges::to<chess_core::FullMoveList>();
}

auto match_san_move_wildcard_piece_type(const SANMove &san_move, const chess_core::FullMoveList &moves) -> chess_core::FullMoveList {
    return moves | std::views::filter([&san_move](const chess_core::FullMove &move) { return san_move_matches_any_piece_type(san_move, move); }) |
           std::ranges::to<chess_core::FullMoveList>();
}

auto generate_san_move(const chess_core::Move &move, const chess_core::MoveList &moves, const chess_core::Bitboard &board) -> std::optional<SANMove> {
    std::stringstream san_string;
    const auto moving_piece = board.get_piece(move.source());
    if (!chess_core::move_list_contains(moves, move, chess_core::FullMoveCompare{})) {
        return std::nullopt;
    }
    if (move.is_castling()) {
        return SANMove{.san_string = (move.target().file() == chess_core::File{'c'}) ? "O-O-O" : "O-O", .moving_piece = moving_piece, .target_square = move.target()};
    }
    const auto matching_moves = find_piece_moves_to_target(moving_piece, move.target(), moves, board);
    if (matching_moves.empty()) {
        return std::nullopt;
    }
    Disambiguation disambiguation{};

    if (moving_piece.type() != chess_core::PieceType::Pawn) {
        san_string << moving_piece.piece_char_colorless();
    }
    if (moving_piece.type() == chess_core::PieceType::Pawn) {
        if (move.is_capture()) {
            san_string << move.source().file().name();
        }
    } else if (matching_moves.size() > 1) {
        disambiguation = determine_disambiguation(move, matching_moves);
        if (disambiguation.first.has_value()) {
            san_string << disambiguation.first.value().name();
        }
        if (disambiguation.second.has_value()) {
            san_string << std::to_string(disambiguation.second.value().rank + 1);
        }
    }
    if (move.is_capture()) {
        san_string << 'x';
    }
    san_string << to_string(move.target());
    if (move.is_promotion()) {
        san_string << '=' << move.promotion_piece(moving_piece.color()).piece_char_colorless();
    }
    return SANMove{
        .san_string = san_string.str(),
        .moving_piece = moving_piece,
        .target_square = move.target(),
        .capturing = move.is_capture(),
        .promotion = move.is_promotion() ? std::make_optional(move.promotion_piece(moving_piece.color())) : std::nullopt,
        .disambiguation_file = disambiguation.first,
        .disambiguation_rank = disambiguation.second,
    };
}

} // namespace chess_game
