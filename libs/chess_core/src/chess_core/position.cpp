/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include "chess_core/position.h"
#include "chess_core/move.h"
#include "chess_core/position_types.h"

namespace chess_core {

auto Position::make_move(const Move &move) -> PositionMoveInfo {
    const auto prev_state = state();
    move_piece_hash(move);
    updateFullmoveNumber();
    updateHalfmoveClock(move);
    updateEnPassant(move);
    updateCastlingRights(move);
    const auto move_info = m_board.make_move(move);
    m_state.side_to_move = other_color(m_state.side_to_move);
    m_hash.swap_side();
    return PositionMoveInfo{.move_info = move_info, .state = prev_state};
}

auto Position::move_piece_hash(const Move &move) -> void {
    if (move.is_capture()) {
        const auto captured_square = move.capture_target();
        m_hash.clear_piece(m_board.get_piece(captured_square), captured_square);
    }
    const auto moving_piece = m_board.get_piece(move.source());
    if (move.is_promotion()) {
        m_hash.clear_piece(moving_piece, move.source());
        m_hash.set_piece(move.promotion_piece(moving_piece.color()), move.target());
    } else {
        m_hash.move_piece(moving_piece, move.source(), move.target());
    }
    if (move.is_castling()) {
        if (move.castling_direction() == CastlingDirection::KingsideCastling) {
            // Kingside castling
            m_hash.move_piece(Piece{PieceType::Rook, moving_piece.color()}, Square{File{'H'}, move.target().rank()}, Square{File{'F'}, move.target().rank()});
        } else {
            // Queenside castling
            m_hash.move_piece(Piece{PieceType::Rook, moving_piece.color()}, Square{File{'A'}, move.target().rank()}, Square{File{'D'}, move.target().rank()});
        }
    }
}

auto Position::updateFullmoveNumber() -> void {
    if (m_state.side_to_move == Color::Black) {
        m_state.fullmove_number++;
    }
}

auto Position::updateHalfmoveClock(const Move &move) -> void {
    if (move.is_capture() || m_board.get_piece(move.source()).type() == PieceType::Pawn) {
        m_state.halfmove_clock = 0;
    } else {
        m_state.halfmove_clock++;
    }
}

auto Position::updateEnPassant(const Move &move) -> void {
    if (move.is_pawn_double_step()) {
        if (move.source().rank().rank > move.target().rank().rank) {
            m_state.en_passant_target = Square{File{move.source().file().file}, Rank{move.source().rank().rank - 1}};
        } else {
            m_state.en_passant_target = Square{File{move.source().file().file}, Rank{move.source().rank().rank + 1}};
        }
        m_hash.set_enpassant(move.source().file());
    } else {
        if (m_state.en_passant_target.valid()) {
            m_hash.clear_enpassant(m_state.en_passant_target.file());
        }
        m_state.en_passant_target = Square::None;
    }
}

auto Position::updateCastlingRights(const Move &move) -> void {
    const auto moving_piece = m_board.get_piece(move.source());
    CastlingRights old_rights = m_state.castling_rights;
    if (moving_piece == Piece::WhiteKing) {
        m_state.castling_rights.set_white_king(false);
        m_state.castling_rights.set_white_queen(false);
    } else if (moving_piece == Piece::WhiteRook) {
        if (move.source() == Square::H1) {
            m_state.castling_rights.set_white_king(false);
        } else if (move.source() == Square::A1) {
            m_state.castling_rights.set_white_queen(false);
        }
    } else if (moving_piece == Piece::BlackKing) {
        m_state.castling_rights.set_black_king(false);
        m_state.castling_rights.set_black_queen(false);
    } else if (moving_piece == Piece::BlackRook) {
        if (move.source() == Square::H8) {
            m_state.castling_rights.set_black_king(false);
        } else if (move.source() == Square::A8) {
            m_state.castling_rights.set_black_queen(false);
        }
    }
    if (move.is_capture()) {
        if (move.target() == Square::A1) {
            m_state.castling_rights.set_white_queen(false);
        } else if (move.target() == Square::H1) {
            m_state.castling_rights.set_white_king(false);
        } else if (move.target() == Square::A8) {
            m_state.castling_rights.set_black_queen(false);
        } else if (move.target() == Square::H8) {
            m_state.castling_rights.set_black_king(false);
        }
    }
    if (m_state.castling_rights != old_rights) {
        m_hash.switch_castling(old_rights, m_state.castling_rights);
    }
}

auto Position::unmake_move(const PositionMoveInfo &info) -> void {
    unmove_piece_hash(info.move_info);
    m_board.unmake_move(info.move_info);
    if (m_state.en_passant_target.valid()) {
        m_hash.clear_enpassant(m_state.en_passant_target.file());
    }
    if (m_state.castling_rights != info.state.castling_rights) {
        m_hash.switch_castling(m_state.castling_rights, info.state.castling_rights);
    }
    m_state = info.state;
    if (m_state.en_passant_target.valid()) {
        m_hash.set_enpassant(m_state.en_passant_target.file());
    }
    m_hash.swap_side();
}

auto Position::unmove_piece_hash(const MoveInfo &info) -> void {
    const auto &move = info.move;
    if (move.is_promotion()) {
        m_hash.clear_piece(move.promotion_piece(info.moving_piece.color()), move.target());
        m_hash.set_piece(info.moving_piece, move.source());
    } else {
        m_hash.move_piece(info.moving_piece, move.target(), move.source());
    }
    if (move.is_capture()) {
        m_hash.set_piece(info.captured_piece, move.capture_target());
    }
    if (move.is_castling()) {
        if (move.castling_direction() == CastlingDirection::KingsideCastling) {
            m_hash.move_piece(Piece{PieceType::Rook, info.moving_piece.color()}, Square{File{'F'}, move.source().rank()}, Square{File{'H'}, move.source().rank()});
        } else {
            m_hash.move_piece(Piece{PieceType::Rook, info.moving_piece.color()}, Square{File{'D'}, move.source().rank()}, Square{File{'A'}, move.source().rank()});
        }
    }
}

auto Position::all_legal_moves() const -> MoveList {
    return m_board.all_legal_moves(state());
}

auto Position::capture_moves() const -> MoveList {
    return m_board.capture_moves(state());
}

auto Position::is_king_in_check(Color color) const -> bool {
    const auto king_sq = m_board.find_king(color);
    if (king_sq.valid()) {
        return m_board.is_attacked(king_sq, other_color(color));
    }
    return false;
}

auto Position::check_state() const -> CheckState {
    if (is_king_in_check(m_state.side_to_move)) {
        if (all_legal_moves().empty()) {
            return CheckState::Checkmate;
        }
        return CheckState::Check;
    }
    if (all_legal_moves().empty()) {
        return CheckState::Stalemate;
    }
    return CheckState::None;
}

auto Position::piece_placement() const -> PiecePlacement {
    PiecePlacement pieces{};
    for (auto square = Square::A1; square.valid(); ++square) {
        const auto piece = m_board.get_piece(square);
        pieces[square.index()] = piece;
    }
    return pieces;
}

auto Position::operator==(const Position &rhs) const -> bool {
    return m_board == rhs.m_board && m_state == rhs.m_state;
}

} // namespace chess_core
