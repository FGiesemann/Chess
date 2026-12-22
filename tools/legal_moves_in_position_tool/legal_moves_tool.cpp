/* ************************************************************************** *
 * Chess Core                                                                 *
 * Data structures and algorithms for chess                                   *
 * ************************************************************************** */

#include "chess_core/position.h"
#include "chess_core_io/move_io.h"

#include <iostream>

auto main(int argc, const char *argv[]) -> int {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <FEN>\n";
        return 1;
    }
    const auto position = chess_core::Position{chess_core::FenString{argv[1]}};
    const auto moves = position.all_legal_moves();
    std::cout << moves;

    return 0;
}
