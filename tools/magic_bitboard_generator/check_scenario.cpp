/* ************************************************************************** *
 * Chess Tools - Magic Bitboard Generator                                     *
 * Search for magic numbers                                                   *
 * ************************************************************************** */

#include "check_scenario.h"
#include "database.h"
#include "magic_bitboard.h"

#include <iostream>

namespace magic_bitboard_generator::check_scenario {

namespace {

auto update_database(const Args &args, const TableSpec &table, const Magics &magics, const TableStats &stats) -> bool {
    if (args.database.empty() || !std::filesystem::exists(args.database)) {
        return false;
    }
    Database database = DatabaseReader{args.database}.read();
    if (database.record(table.piece, table.square).update_magics(magics, stats)) {
        DatabaseWriter{args.database}.write(database);
        return true;
    }
    return false;
}

} // namespace

auto check_magics(const Args &args) -> void {
    if (!args.database.empty()) {
        if (!std::filesystem::exists(args.database)) {
            std::cerr << "Database could not be opened!\n";
            return;
        }
    }

    for (const auto shift : args.shifts) {
        for (const auto piece : args.piece_types) {
            for (const auto &square : args.squares) {
                TableSpec table{.piece = piece, .square = square};
                std::cout << "Checking magic number for piece " << chess_core::to_string(table.piece) << " at " << to_string(table.square) << '\n';
                MagicBitboardGenerator generator(table);
                const Magics magics{.magic_number = args.magic_number, .shift = shift};
                const auto result = generator.fill_table(magics);

                if (result.successful()) {
                    TableStats stats{.blocker_configs = result.expected_entries, .max_index = result.max_index, .constructive_collisions = result.constructive_collisions};
                    const bool better_result = update_database(args, table, magics, stats);
                    std::cout << std::format(
                        "  Magic number: 0x{:016x} | Index bits: {:2d} | Max index: {:5d}{} {:5d} | Constr. "
                        "coll.: {:3d}\n",
                        magics.magic_number, Magics::magic_number_bits - magics.shift, stats.max_index, better_result ? '*' : ' ', result.expected_entries,
                        result.constructive_collisions
                    );
                } else {
                    std::cout << "  Collisions:\n";
                    std::cout << std::format("    Stored entries: {} / {}", result.stored_entries, result.expected_entries);
                    if (result.expected_entries != 0) {
                        std::cout << std::format(" = {:.2f} %", static_cast<double>(result.stored_entries) * 100.0 / static_cast<double>(result.expected_entries));
                    }
                    std::cout << std::format("\n    Max index: {}\n", result.max_index);
                    std::cout << std::format("    Constructive collisions: {}\n", result.constructive_collisions);
                    std::cout << std::format("    Collision at index: {}\n", result.collision_index.value());
                }
            }
        }
    }
}

} // namespace magic_bitboard_generator::check_scenario
