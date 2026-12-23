/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */
/** \file */

#ifndef CHESS_CORE_MOVE_H
#define CHESS_CORE_MOVE_H

#include "chess_core/piece.h"
#include "chess_core/square.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace chess_core {

enum class CastlingDirection {
    KingsideCastling,
    QueensideCastling,
};

inline auto detect_castling_direction(const Square &source, const Square &target) -> CastlingDirection {
    return source.file().file > target.file().file ? CastlingDirection::QueensideCastling : CastlingDirection::KingsideCastling;
}

/**
 * \brief Describes the move of a piece.
 *
 * The move describes the moving piece, but also contains information about the
 * game position before the move, so that the move can easily be reversed.
 */
class Move {
private:
    auto encode_source(const Square &square) { m_data = (m_data & ~SquareMask) | square.index(); }
    auto encode_target(const Square &square) { m_data = static_cast<std::uint16_t>((m_data & ~(SquareMask << SquareSize)) | (square.index() << SquareSize)); }
public:
    Move() = default;
    Move(const Move &) = default;
    auto operator=(const Move &) -> Move & = default;
    Move(Move &&) = default;
    auto operator=(Move &&) -> Move & = default;
    ~Move() = default;

    static constexpr auto general_move(
        const Square &source, const Square &target, bool is_capture = false, bool is_en_passant = false, std::optional<PieceType> promoted = std::nullopt
    ) -> Move {
        return Move{source, target, is_capture, is_en_passant, promoted};
    }

    static constexpr auto castling_move(const Square &source, const Square &target, CastlingDirection castling_direction) -> Move {
        return Move{source, target, castling_direction};
    }
    static constexpr auto castling_move(const Square &source, const Square &target) -> Move { return castling_move(source, target, detect_castling_direction(source, target)); }

    static constexpr auto pawn_double_step(const Square &source, const Square &target) -> Move { return Move(source, target, false, false, std::nullopt, true); }
    static constexpr auto promotion_move(const Square &source, const Square &target, PieceType promoted, bool is_capture = false) -> Move {
        return general_move(source, target, is_capture, false, promoted);
    }

    auto operator==(const Move &rhs) const -> bool { return m_data == rhs.m_data; }

    [[nodiscard]] auto source() const -> Square { return Square{static_cast<uint8_t>(m_data & SquareMask)}; }
    auto set_source(const Square &square) -> void { encode_source(square); }
    [[nodiscard]] auto target() const -> Square { return Square{static_cast<std::uint8_t>((m_data >> SquareSize) & SquareMask)}; }
    auto set_target(const Square &square) -> void { encode_target(square); }
    [[nodiscard]] auto capture_target() const -> Square { return is_en_passant_capture() ? Square{target().file(), source().rank()} : target(); }

    [[nodiscard]] auto is_capture() const -> bool { return (m_data & CaptureFlag) != 0; }
    auto set_capture() -> void { m_data |= CaptureFlag; }
    auto clear_capture() -> void { m_data &= ~(CaptureFlag | (EnPassantCode << CodeShift)); }
    [[nodiscard]] auto is_en_passant_capture() const -> bool { return code() == EnPassantCode; }
    auto set_en_passant_capture() -> void { m_data |= (CaptureFlag | (EnPassantCode << CodeShift)); }
    auto clear_en_passant_capture() -> void { m_data &= ~(EnPassantCode << CodeShift); }
    [[nodiscard]] auto is_pawn_double_step() const -> bool { return code() == PawnDoubleStepCode; }
    [[nodiscard]] auto is_castling() const -> bool { return code() == KingsideCastlingCode || code() == QueensideCastlingCode; }
    [[nodiscard]] auto is_promotion() const -> bool { return (m_data & PromotionFlag) != 0; }
    [[nodiscard]] auto promotion_type() const -> PieceType { return static_cast<PieceType>((code() & PromotionPieceMask) + 1); }
    [[nodiscard]] auto promotion_piece(const Color &color) const -> Piece { return Piece{promotion_type(), color}; }
    [[nodiscard]] auto castling_direction() const -> CastlingDirection {
        if (code() == KingsideCastlingCode) {
            return CastlingDirection::KingsideCastling;
        }
        return CastlingDirection::QueensideCastling;
    }
    [[nodiscard]] auto fields() const -> std::uint16_t { return m_data & FieldMask; }
private:
    static constexpr int WordLength{sizeof(std::uint16_t) * 8};
    static constexpr int CodeLength{4};
    static constexpr int CodeShift{WordLength - CodeLength};
    static constexpr int SquareSize{6};
    static constexpr int PromotionPieceMask{0b0011};

    [[nodiscard]] auto code() const -> std::uint16_t { return m_data >> CodeShift; }

    static constexpr std::uint16_t SquareMask{0b0000'0000'0011'1111};
    static constexpr std::uint16_t FieldMask{0b0000'1111'1111'1111};

    static constexpr std::uint16_t PawnDoubleStepCode{0b0001};
    static constexpr std::uint16_t KingsideCastlingCode{0b0010};
    static constexpr std::uint16_t QueensideCastlingCode{0b0011};
    static constexpr std::uint16_t EnPassantCode{0b0101};

    static constexpr std::uint16_t CaptureFlag{0b0100'0000'0000'0000};
    static constexpr std::uint16_t PromotionFlag{0b1000'0000'0000'0000};

    std::uint16_t m_data{0};

    constexpr Move(const Square &source, const Square &target, bool is_capture, bool is_en_passant, std::optional<PieceType> promoted, bool is_pawn_double_step = false) {
        encode_source(source);
        encode_target(target);
        if (is_en_passant) {
            m_data |= (EnPassantCode << CodeShift);
        }
        if (is_pawn_double_step) {
            m_data |= (PawnDoubleStepCode << CodeShift);
        }
        if (promoted) {
            std::uint8_t piece_code = static_cast<std::uint8_t>(promoted.value()) - 1;
            m_data |= (piece_code << CodeShift);
            m_data |= PromotionFlag;
        }
        if (is_capture) {
            m_data |= CaptureFlag;
        }
    }

    constexpr Move(const Square &source, const Square &target, CastlingDirection castling_direction) {
        encode_source(source);
        encode_target(target);
        if (castling_direction == CastlingDirection::KingsideCastling) {
            m_data |= KingsideCastlingCode << CodeShift;
        } else {
            m_data |= QueensideCastlingCode << CodeShift;
        }
    }
};

struct MoveInfo {
    explicit MoveInfo(Move m) : move{m} {}
    MoveInfo(Move m, Piece piece) : move{m}, moving_piece{piece} {}
    MoveInfo(Move m, Piece piece, Piece captured) : move{m}, moving_piece{piece}, captured_piece{captured} {}

    Move move;
    Piece moving_piece{Piece::None};
    Piece captured_piece{Piece::None};
};

class Bitboard;
auto to_string(const Move &move) -> std::string;
auto to_string(const Move &move, const Bitboard &board) -> std::string;

struct FullMove {
    Square source;
    Square target;
    Piece moving_piece;
    Piece captured_piece{Piece::None};
    Piece promoted_piece{Piece::None};
    bool en_passant_capture{false};

    [[nodiscard]] auto is_capture() const -> bool { return captured_piece != Piece::None; }
    [[nodiscard]] auto is_promotion() const -> bool { return promoted_piece != Piece::None; }
    [[nodiscard]] auto is_castling() const -> bool {
        return moving_piece.type() == PieceType::King && (source.rank() == target.rank()) && std::abs(source.file().file - target.file().file) == 2;
    }
    [[nodiscard]] auto castling_direction() const -> CastlingDirection { return detect_castling_direction(source, target); }
    [[nodiscard]] auto is_pawn_double_step() const -> bool {
        return moving_piece.type() == PieceType::Pawn && (source.file() == target.file()) && std::abs(source.rank().rank - target.rank().rank) == 2;
    }
};

auto to_string(const FullMove &move) -> std::string;

/**
 * \brief Partial comparison of two moves.
 *
 * Two moves are considered equal by this function, if they
 *   - have the same starting and target squares,
 *   - are both captures or both not captures,
 *   - are both en passant or both not en passant,
 *   - are both castling moves or both not castling moves.
 * Promotions are ignored.
 * \param move1 The first move to compare.
 * \param move2 The second move to compare.
 * \return If the moves are equal according to the criteria above.
 */
inline auto is_moving_same_piece(const Move &move1, const Move &move2) -> bool {
    return move1.fields() == move2.fields() && move1.is_capture() == move2.is_capture() && move1.is_en_passant_capture() == move2.is_en_passant_capture() &&
           move1.is_castling() == move2.is_castling() && move1.castling_direction() == move2.castling_direction();
}

inline auto is_moving_same_piece(const FullMove &move1, const FullMove &move2) -> bool {
    return move1.source == move2.source && move1.target == move2.target && move1.captured_piece == move2.captured_piece && move1.en_passant_capture == move2.en_passant_capture &&
           move1.is_castling() == move2.is_castling() && ((move1.is_castling() && move1.castling_direction() == move2.castling_direction()) || !move1.is_castling());
}

/**
 * \brief Partial comparison of two moves with check for promotion.
 *
 * The two moves are compared with the is_moving_same_piece function.
 * Additionally, the first argument is checked, if it contains a promotion to
 * the given piece.
 * \param move1 The first move to compare.
 * \param move2 The second move to compare.
 * \param promoted The promoted piece type.
 * \return If the moves are equal according to the criteria above.
 */
inline auto is_moving_same_piece_and_promotes(const Move &move1, const Move &move2, PieceType promoted) -> bool {
    return is_moving_same_piece(move1, move2) && move1.is_promotion() && move1.promotion_type() == promoted;
}

/**
 * \brief Function object to compare moves.
 *
 * Compares moves according to the is_moving_same_piece function.
 */
template<typename MoveType>
struct BasicMoveCompare {
    /**
     * \brief Comparison of two moves.
     *
     * Compares two moves according to the is_moving_same_piece function.
     * \param move1 The first move to compare.
     * \param move2 The second move to compare.
     * \return If the moves are equal according to the is_moving_same_piece function.
     */
    auto operator()(const MoveType &move1, const MoveType &move2) const -> bool { return is_moving_same_piece(move1, move2); }
};

/**
 * \brief Function object to compare moves.
 *
 * Compares two moves with the equality operator.
 */
struct FullMoveCompare {
    auto operator()(const Move &move1, const Move &move2) const -> bool { return move1 == move2; }
};

/**
 * \brief Function object to compare moves with check for promotion.
 *
 * Compares moves according to the is_moving_same_piece_and_promotes function.
 */
struct PromotionMoveCompare {
    /**
     * \brief Construct a compare object with a given promoted piece.
     *
     * \param promoted_piece The promoted piece.
     */
    PromotionMoveCompare(PieceType promoted_piece) : promoted{promoted_piece} {}

    /**
     * \brief Comparison of two moves.
     *
     * Compares two moves according to the is_moving_same_piece_and_promotes
     * function.
     * \param move1 The first move to compare.
     * \param move2 The second move to compare.
     * \return If the moves are equal according to the is_moving_same_piece_and_promotes function.
     */
    auto operator()(const Move &move1, const Move &move2) const -> bool;

    PieceType promoted; ///< The promoted piece.
};

/**
 * \brief A list of moves.
 */
using MoveList = std::vector<Move>;

inline constexpr std::size_t move_list_initial_size = 128;

auto to_string(const MoveList &moves) -> std::string;

/**
 * \brief Checks if a move list contains a given move.
 *
 * For comparison of moves, a binary predicate can be given. By default, the
 * predicate is the is_moving_same_piece function.
 * \tparam BinaryPred Type of the equality check for moves.
 * \param list The list to check.
 * \param move The move to find in the list.
 * \param pred The predicate used to compare two moves.
 * \return If the list contains a move accurding to the comparison fucntion.
 */
template<typename ListT = MoveList, typename BinaryPred = BasicMoveCompare<typename ListT::value_type>>
auto move_list_contains(const ListT &list, const typename ListT::value_type &move, BinaryPred pred = BasicMoveCompare<typename ListT::value_type>{}) -> bool {
    return std::any_of(list.begin(), list.end(), [&move, &pred](const ListT::value_type &candidate) -> bool { return pred(candidate, move); });
}

/**
 * \brief Checks if a move list contains a move with all promotions.
 *
 * Checks, if the list contains moves that correspond to the given move (via
 * is_moving_same_piece function) and additionally promote to all four possible
 * pieces (Rook, Knight, Bishop, Queen).
 * \param list The list to check.
 * \param move The move to find in the list.
 * \return If the list contains a move with all promotions.
 */
auto move_list_contains_promotions(const MoveList &list, const Move &move) -> bool;

auto full_move(const Move &move, const Bitboard &board) -> FullMove;

auto move(const FullMove &full_move) -> Move;

using FullMoveList = std::vector<FullMove>;

auto full_move_list(const MoveList &moves, const Bitboard &board) -> FullMoveList;

} // namespace chess_core

#endif
