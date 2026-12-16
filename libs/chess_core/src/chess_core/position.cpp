/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include "chess_core/position.h"

namespace chess_core {

auto Position::make_move(const Move &move) -> void {
    move_piece_hash(move);
    m_board.make_move(move);
    updateFullmoveNumber();
    updateHalfmoveClock(move);
    updateEnPassant(move);
    updateCastlingRights(move);
    m_state.side_to_move = other_color(m_state.side_to_move);
    m_hash.swap_side();
}

auto Position::move_piece_hash(const Move &move) -> void {
    if (move.is_capture()) {
        if (move.is_en_passant_capture()) {
            m_hash.clear_piece(move.captured, Square{move.target.file(), move.source.rank()});
        } else {
            m_hash.clear_piece(move.captured, move.target);
        }
    }
    if (move.promoted) {
        m_hash.clear_piece(move.piece, move.source);
        m_hash.set_piece(move.promoted.value(), move.target);
    } else {
        m_hash.move_piece(move.piece, move.source, move.target);
    }
    if (move.is_castling()) {
        if (move.source.file().file < move.target.file().file) {
            // Kingside castling
            m_hash.move_piece(Piece{PieceType::Rook, move.piece.color()}, Square{File{'H'}, move.target.rank()}, Square{File{'F'}, move.target.rank()});
        } else {
            // Queenside castling
            m_hash.move_piece(Piece{PieceType::Rook, move.piece.color()}, Square{File{'A'}, move.target.rank()}, Square{File{'D'}, move.target.rank()});
        }
    }
}

auto Position::updateFullmoveNumber() -> void {
    if (m_state.side_to_move == Color::Black) {
        m_state.fullmove_number++;
    }
}

auto Position::updateHalfmoveClock(const Move &move) -> void {
    if (move.is_capture() || move.piece.type() == PieceType::Pawn) {
        m_state.halfmove_clock = 0;
    } else {
        m_state.halfmove_clock++;
    }
}

auto Position::updateEnPassant(const Move &move) -> void {
    if (move.piece.type() == PieceType::Pawn && move.is_double_step()) {
        if (move.source.rank().rank > move.target.rank().rank) {
            m_state.en_passant_target = Square{File{move.source.file().file}, Rank{move.source.rank().rank - 1}};
        } else {
            m_state.en_passant_target = Square{File{move.source.file().file}, Rank{move.source.rank().rank + 1}};
        }
        m_hash.set_enpassant(move.source.file());
    } else {
        if (m_state.en_passant_target.valid()) {
            m_hash.clear_enpassant(m_state.en_passant_target.file());
        }
        m_state.en_passant_target = Square::None;
    }
}

auto Position::updateCastlingRights(const Move &move) -> void {
    CastlingRights old_rights = m_state.castling_rights;
    if (move.piece == Piece::WhiteKing) {
        m_state.castling_rights.set_white_king(false);
        m_state.castling_rights.set_white_queen(false);
    } else if (move.piece == Piece::WhiteRook) {
        if (move.source == Square::H1) {
            m_state.castling_rights.set_white_king(false);
        } else if (move.source == Square::A1) {
            m_state.castling_rights.set_white_queen(false);
        }
    } else if (move.piece == Piece::BlackKing) {
        m_state.castling_rights.set_black_king(false);
        m_state.castling_rights.set_black_queen(false);
    } else if (move.piece == Piece::BlackRook) {
        if (move.source == Square::H8) {
            m_state.castling_rights.set_black_king(false);
        } else if (move.source == Square::A8) {
            m_state.castling_rights.set_black_queen(false);
        }
    }
    if (move.is_capture()) {
        if (move.target == Square::A1) {
            m_state.castling_rights.set_white_queen(false);
        } else if (move.target == Square::H1) {
            m_state.castling_rights.set_white_king(false);
        } else if (move.target == Square::A8) {
            m_state.castling_rights.set_black_queen(false);
        } else if (move.target == Square::H8) {
            m_state.castling_rights.set_black_king(false);
        }
    }
    if (m_state.castling_rights != old_rights) {
        m_hash.switch_castling(old_rights, m_state.castling_rights);
    }
}

auto Position::unmake_move(const Move &move) -> void {
    unmove_piece_hash(move);
    m_board.unmake_move(move);
    resetFullmoveNumber(move);
    resetHalfmoveClock(move);
    resetEnPassant(move);
    resetCastlingRights(move);
    m_state.side_to_move = other_color(m_state.side_to_move);
    m_hash.swap_side();
}

auto Position::unmove_piece_hash(const Move &move) -> void {
    if (move.promoted) {
        m_hash.clear_piece(move.promoted.value(), move.target);
        m_hash.set_piece(move.piece, move.source);
    } else {
        m_hash.move_piece(move.piece, move.target, move.source);
    }
    if (move.is_capture()) {
        if (move.capturing_en_passant) {
            m_hash.set_piece(move.captured, Square{move.target.file(), move.source.rank()});
        } else {
            m_hash.set_piece(move.captured, move.target);
        }
    }
    if (move.is_castling()) {
        if (move.source.file().file < move.target.file().file) {
            // Kingside castling
            m_hash.move_piece(Piece{PieceType::Rook, move.piece.color()}, Square{File{'F'}, move.source.rank()}, Square{File{'H'}, move.source.rank()});
        } else {
            // Queenside castling
            m_hash.move_piece(Piece{PieceType::Rook, move.piece.color()}, Square{File{'D'}, move.source.rank()}, Square{File{'A'}, move.source.rank()});
        }
    }
}

auto Position::resetFullmoveNumber(const Move &move) -> void {
    if (move.piece.color() == Color::Black) {
        m_state.fullmove_number--;
    }
}

auto Position::resetHalfmoveClock(const Move &move) -> void {
    m_state.halfmove_clock = move.halfmove_clock_before;
}

auto Position::resetEnPassant(const Move &move) -> void {
    if (m_state.en_passant_target.valid()) {
        m_hash.clear_enpassant(m_state.en_passant_target.file());
    }
    if (move.en_passant_target_before.valid()) {
        m_state.en_passant_target = move.en_passant_target_before;
        m_hash.set_enpassant(m_state.en_passant_target.file());
    } else {
        m_state.en_passant_target = Square::None;
    }
}

auto Position::resetCastlingRights(const Move &move) -> void {
    if (m_state.castling_rights != move.castling_rights_before) {
        m_hash.switch_castling(m_state.castling_rights, move.castling_rights_before);
    }
    m_state.castling_rights = move.castling_rights_before;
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
