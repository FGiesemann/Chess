/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */
/** \file */

#include "chess_core/move.h"
#include "chess_core/bitboard.h"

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

auto BasicMoveCompare::operator()(const Move &move1, const Move &move2) const -> bool {
    return is_moving_same_piece(move1, move2);
}

auto PromotionMoveCompare::operator()(const Move &move1, const Move &move2) const -> bool {
    return is_moving_same_piece_and_promotes(move1, move2, promoted);
}

auto move_list_contains_promotions(const MoveList &list, const Move &move) -> bool {
    return move_list_contains(list, move, PromotionMoveCompare{PieceType::Rook}) && move_list_contains(list, move, PromotionMoveCompare{PieceType::Knight}) &&
           move_list_contains(list, move, PromotionMoveCompare{PieceType::Bishop}) && move_list_contains(list, move, PromotionMoveCompare{PieceType::Queen});
}

} // namespace chess_core
