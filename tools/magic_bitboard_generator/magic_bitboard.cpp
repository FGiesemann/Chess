/* ************************************************************************** *
 * Chess Tools - Magic Bitboard Generator                                     *
 * Search for magic numbers                                                   *
 * ************************************************************************** */

#include "magic_bitboard.h"

#include <chess_core/magic.h>

#include <random>

namespace magic_bitboard_generator {

auto MagicBitboardGenerator::fill_table(const Magics &magics) const -> GeneratorResult {
    GeneratorResult result{};
    const std::size_t table_size = 1ULL << (64 - magics.shift);
    result.table.resize(table_size);
    std::vector<bool> occupied(table_size, false);

    const auto blocker_mask = chess_core::blocker_mask(m_spec.piece, m_spec.square);
    result.expected_entries = chess_core::blocker_config_count(blocker_mask);

    chess_core::Bitmap blockers{};
    do { // NOLINT(cppcoreguidelines-avoid-do-while)
        const auto index = chess_core::magic_index(blockers, magics.magic_number, magics.shift);
        result.max_index = std::max(result.max_index, index);

        const auto attack_map = chess_core::attack_bitmap(m_spec.piece, m_spec.square, blockers);

        if (occupied[index]) {
            if (result.table[index] != attack_map) {
                result.collision_index = index;
                return result;
            }
            result.constructive_collisions++;
        } else {
            occupied[index] = true;
            result.stored_entries++;
            result.table[index] = attack_map;
        }
        blockers = chess_core::next_blocker_config(blockers, blocker_mask);
    } while (!blockers.empty());

    return result;
}

auto MagicBitboardGenerator::search(const SearchParams &params) -> SearchResult {
    auto rnd_dev = std::random_device{};
    m_prng.seed(m_rand_seed == 0 ? static_cast<std::uint64_t>(rnd_dev()) << 32 | rnd_dev() : m_rand_seed);
    SearchResult search_result{};

    for (std::uint8_t shift : params.shifts) {
        search_result.generator_result.max_index = std::numeric_limits<std::uint64_t>::max();
        for (std::uint64_t i = 0; i < params.max_tries; ++i) {
            search_result.tries++;
            const auto magic_number = m_prng.get();
            const auto magics = Magics{.magic_number = magic_number, .shift = shift};
            const auto result = fill_table(magics);
            const auto updated = update_result(search_result, {.magic_number = magic_number, .shift = shift}, result);

            if (updated && m_early_exit) {
                return search_result;
            }
        }
    }
    return search_result;
}

auto MagicBitboardGenerator::update_result(SearchResult &search_result, const Magics &magics, const GeneratorResult &result) -> bool {
    if (result.successful()) {
        if (result.max_index < search_result.generator_result.max_index) {
            search_result.magics = magics;
            search_result.generator_result = result;
            if (m_progress_callback) {
                m_progress_callback(search_result);
            }
            return true;
        }
        if (m_report_all_magics && m_progress_callback) {
            SearchResult r{search_result};
            r.magics = magics;
            r.generator_result = result;
            m_progress_callback(r);
            return false;
        }
    }
    return false;
}

auto make_shift_range(std::uint8_t start, std::uint8_t end) -> Shifts {
    int inc = start < end ? 1 : -1;
    Shifts shifts{};
    for (int i = start; i != end; i += inc) {
        shifts.push_back(static_cast<std::uint8_t>(i));
    }
    if (start != end) {
        shifts.push_back(end);
    }
    return shifts;
}

} // namespace magic_bitboard_generator
