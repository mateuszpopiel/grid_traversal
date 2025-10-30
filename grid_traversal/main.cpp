#include "grid_factory/grid_factory.hpp"
#include "managers/grid_traversal_manager.hpp"
#include "utils/path_utils.hpp"
#include "validators/input_validator.hpp"

#include <iostream>

using namespace grid_traversal;

int main(int argc, char **argv) {
  if (!validators::are_program_arguments_valid(argc, argv)) {
    return 1;
  }

  auto maybe_grid = grid_factory::GridFactory::build_grid(argv[1]);
  if (!maybe_grid.has_value()) {
    std::cerr << "Failed to build grid from file: " << argv[1] << "\n"
              << "Validate that the file is formatted correctly.\n";
    return 1;
  }

  const auto grid = std::move(maybe_grid.value());
  const uint64_t movement_points = std::stoull(argv[2]);
  managers::GridTraversalManager grid_traversal_manager(std::move(grid));
  auto starting_cell = grid_traversal_manager.get_best_starting_cell();
  auto path =
      grid_traversal_manager.get_traversal_path(starting_cell, movement_points);
  utils::print_path(std::move(path));

  return 0;
}
