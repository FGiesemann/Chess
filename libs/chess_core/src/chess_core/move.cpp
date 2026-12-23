/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */
/** \file */

#include "chess_core/move.h"
#include "chess_core/bitboard.h"

#include <ranges>
#include <sstream>

namespace chess_core {

auto to_string(const Move &move) -> std::string {
    std::stringstream sstr;
    sstr << move.source().file().name() << move.source().rank().rank + 1;
    sstr << (move.is_capture() ? 'x' : '-');
    sstr << move.target().file().name() << move.target().rank().rank + 1;
    if (move.is_promotion()) {
        sstr << "=" << piece_type_char(move.promotion_type());
    }
    if (move.is_en_passant_capture()) {
        sstr << " ep";
    }
    return sstr.str();
}

auto to_string(const Move &move, const Bitboard &board) -> std::string {
    std::stringstream sstr;
    const auto moving_piece = board.get_piece(move.source());
    if (moving_piece.type() != PieceType::Pawn) {
        sstr << moving_piece.piece_char_colorless();
    }
    sstr << move.source().file().name() << move.source().rank().rank + 1;
    if (move.is_capture()) {
        const auto captured_piece = board.get_piece(move.capture_target());
        sstr << 'x' << captured_piece.piece_char_colorless();
    } else {
        sstr << "-";
    }
    sstr << move.target().file().name() << move.target().rank().rank + 1;
    if (move.is_promotion()) {
        sstr << "=" << piece_type_char(move.promotion_type());
    }
    if (move.is_en_passant_capture()) {
        sstr << " ep";
    }
    return sstr.str();
}

auto to_string(const FullMove &move) -> std::string {
    std::stringstream sstr;
    if (move.moving_piece.type() != PieceType::Pawn) {
        sstr << move.moving_piece.piece_char_colorless();
    }
    sstr << move.source.file().name() << move.source.rank().rank + 1;
    if (move.is_capture()) {
        sstr << 'x' << move.captured_piece.piece_char_colorless();
    } else {
        sstr << '-';
    }
    sstr << move.target.file().name() << move.target.rank().rank + 1;
    if (move.is_promotion()) {
        sstr << "=" << piece_type_char(move.promoted_piece.type());
    }
    if (move.en_passant_capture) {
        sstr << " ep";
    }
    return sstr.str();
}

auto to_string(const MoveList &moves) -> std::string {
    return std::views::transform(moves, [](const Move &move) -> std::string { return to_string(move); }) | std::views::join_with(std::string(", ")) |
           std::ranges::to<std::string>();
}

auto PromotionMoveCompare::operator()(const Move &move1, const Move &move2) const -> bool {
    return is_moving_same_piece_and_promotes(move1, move2, promoted);
}

auto move_list_contains_promotions(const MoveList &list, const Move &move) -> bool {
    return move_list_contains(list, move, PromotionMoveCompare{PieceType::Rook}) && move_list_contains(list, move, PromotionMoveCompare{PieceType::Knight}) &&
           move_list_contains(list, move, PromotionMoveCompare{PieceType::Bishop}) && move_list_contains(list, move, PromotionMoveCompare{PieceType::Queen});
}

auto full_move(const Move &move, const Bitboard &board) -> FullMove {
    const auto moving_piece = board.get_piece(move.source());
    return FullMove{
        .source = move.source(),
        .target = move.target(),
        .moving_piece = moving_piece,
        .captured_piece = move.is_capture() ? board.get_piece(move.capture_target()) : Piece::None,
        .promoted_piece = move.is_promotion() ? move.promotion_piece(moving_piece.color()) : Piece::None,
        .en_passant_capture = move.is_en_passant_capture(),
    };
}

auto full_move_list(const MoveList &moves, const Bitboard &board) -> FullMoveList {
    FullMoveList full_moves(moves.size());
    for (const auto &move : moves) {
        full_moves.push_back(full_move(move, board));
    }
    return full_moves;
}

auto move(const FullMove &full_move) -> Move {
    if (full_move.is_castling()) {
        return Move::castling_move(full_move.source, full_move.target);
    }
    if (full_move.is_promotion()) {
        return Move::promotion_move(full_move.source, full_move.target, full_move.promoted_piece.type(), full_move.is_capture());
    }
    if (full_move.is_pawn_double_step()) {
        return Move::pawn_double_step(full_move.source, full_move.target);
    }
    return Move::general_move(full_move.source, full_move.target, full_move.is_capture(), full_move.en_passant_capture);
}

} // namespace chess_core
