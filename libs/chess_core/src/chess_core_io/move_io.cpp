/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include "chess_core_io/move_io.h"

#include <algorithm>
#include <iostream>

namespace chess_core {

auto operator<<(std::ostream &os, const Move &move) -> std::ostream & {
    return os << to_string(move);
}

auto operator<<(std::ostream &os, const MoveList &moves) -> std::ostream & {
    std::ranges::for_each(moves, [&](const Move &move) { os << move << '\n'; });
    return os;
}

} // namespace chess_core
