/* ************************************************************************** *
 * Chess UCI                                                                  *
 * Universal Chess Interface for Chess Engines                                *
 * ************************************************************************** */

#include "chess_uci/move.h"

#include <ranges>

namespace chess_uci {

namespace {
constexpr size_t min_uci_move_length{4};
constexpr size_t max_uci_move_length{5};

auto is_valid_file(char file) -> bool {
    return file >= 'a' && file <= 'h';
}

auto is_valid_rank(char rank) -> bool {
    return rank >= '1' && rank <= '8';
}

auto is_valid_promotion_piece(char piece) -> bool {
    return piece == 'q' || piece == 'r' || piece == 'b' || piece == 'n';
}
} // namespace

auto convert_move(const UCIMove &move, const chess_core::Position &position) -> std::optional<chess_core::Move> {
    const auto legal_moves = position.all_legal_moves();
    const auto matches = match_move(move, legal_moves);
    if (matches.size() == 1) {
        return matches[0];
    }
    return std::nullopt;
}

auto convert_legal_move(const UCIMove &move, const chess_core::Position &position) -> std::optional<chess_core::Move> {
    chess_core::Move result{};
    const auto &board = position.board();
    const auto piece = board.get_piece(move.from);
    if (piece == chess_core::Piece::None) {
        return {};
    }
    result.set_source(move.from);
    result.set_target(move.to);
    if (piece.type() == chess_core::PieceType::King) {
        if (move.from.rank() == move.to.rank() && std::abs(move.from.file().file - move.to.file().file) == 2) {
            return chess_core::Move::castling_move(move.from, move.to);
        }
    }
    const auto captured_piece = board.get_piece(move.to);
    if (captured_piece != chess_core::Piece::None) {
        result.set_capture();
    }
    if (board.get_piece(move.from).type() == chess_core::PieceType::Pawn) {
        if (move.from.file() != move.to.file() && captured_piece == chess_core::Piece::None) {
            result.set_en_passant_capture();
        }
        if (std::abs(move.from.rank().rank - move.to.rank().rank) == 2) {
            return chess_core::Move::pawn_double_step(move.from, move.to);
        }
    }
    if (move.promotion_piece.has_value()) {
        return chess_core::Move::promotion_move(move.from, move.to, move.promotion_piece.value(), captured_piece != chess_core::Piece::None);
    }
    return result;
}

auto to_string(const UCIMove &move) -> std::string {
    std::string result{to_string(move.from)};
    result += to_string(move.to);
    if (move.promotion_piece.has_value()) {
        result += chess_core::Piece{move.promotion_piece.value(), chess_core::Color::Black}.piece_char();
    }
    return result;
}

auto parse_uci_move(const std::string &uci_str) -> std::expected<UCIMove, UCIParserError> {
    if (uci_str.length() < min_uci_move_length) {
        return std::unexpected{UCIParserError{.type = UCIParserErrorType::MissingData, .uci_str = uci_str}};
    }
    if (uci_str.length() > max_uci_move_length) {
        return std::unexpected{UCIParserError{.type = UCIParserErrorType::UnexpectedToken, .uci_str = uci_str}};
    }
    if (!is_valid_file(uci_str[0]) || !is_valid_file(uci_str[2])) {
        return std::unexpected{UCIParserError{.type = UCIParserErrorType::InvalidFile, .uci_str = uci_str}};
    }
    if (!is_valid_rank(uci_str[1]) || !is_valid_rank(uci_str[3])) {
        return std::unexpected{UCIParserError{.type = UCIParserErrorType::InvalidRank, .uci_str = uci_str}};
    }
    if (uci_str.length() == max_uci_move_length && !is_valid_promotion_piece(uci_str[4])) {
        return std::unexpected{UCIParserError{.type = UCIParserErrorType::InvalidPromotionPiece, .uci_str = uci_str}};
    }

    chess_core::Square from = chess_core::Square{chess_core::File{uci_str[0]}, chess_core::Rank{uci_str[1] - '1'}};
    chess_core::Square to = chess_core::Square{chess_core::File{uci_str[2]}, chess_core::Rank{uci_str[3] - '1'}};
    std::optional<chess_core::PieceType> promotion_piece{std::nullopt};
    if (uci_str.length() == max_uci_move_length) {
        promotion_piece = chess_core::piece_type_from_char(uci_str[4]);
    }

    return UCIMove{from, to, promotion_piece};
}

auto uci_move_matches(const UCIMove &uci_move, const chess_core::Move &move) -> bool {
    return move.source() == uci_move.from && move.target() == uci_move.to &&
           ((move.is_promotion() && move.promotion_type() == uci_move.promotion_piece) || (!move.is_promotion() && !uci_move.promotion_piece.has_value()));
}

auto match_move(const UCIMove &move, const chess_core::MoveList &moves) -> chess_core::MoveList {
    return moves | std::views::filter([&move](const chess_core::Move &candidate) { return uci_move_matches(move, candidate); }) | std::ranges::to<chess_core::MoveList>();
}

} // namespace chess_uci
