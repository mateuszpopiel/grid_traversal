#include "managers/grid_traversal_manager.hpp"
#include "algorithms/a_star.hpp"
#include "algorithms/breadth_first_search.hpp"
#include "algorithms/depth_first_search.hpp"

#include <cassert>
#include <stdexcept>

namespace grid_traversal::managers {

GridTraversalManager::GridTraversalManager(
    std::shared_ptr<const grid::Grid> grid)
    : grid_(std::move(grid)) {
  if (grid_ == nullptr) {
    throw std::invalid_argument("Invalid grid was provided.");
  }
}

std::stack<grid::Cell>
GridTraversalManager::get_traversal_path(const grid::Cell &start_cell,
                                         uint64_t movement_points) {
  visited_cells_ = get_empty_visited_cells();
  auto traversal_path = std::stack<grid::Cell>{};
  traversal_path.push(start_cell);

  while (movement_points > 0) {
    const auto current_cell = traversal_path.top();

    visited_cells_[grid_->cell_to_index(current_cell)] = true;

    auto nearest_unvisited_cell =
        algorithms::BreadthFirstSearch(grid_).find_closest_unvisited_cell(
            current_cell, visited_cells_);
    if (!nearest_unvisited_cell.has_value()) {
      break;
    }

    auto maybe_path_to_nearest_cell =
        algorithms::AStar(grid_, current_cell, nearest_unvisited_cell.value())
            .find_shortest_path();
    if (!maybe_path_to_nearest_cell.has_value()) {
      break;
    }
    movement_points = update_path_using_movement_points(
        std::move(maybe_path_to_nearest_cell.value()), movement_points,
        traversal_path);
  }

  return traversal_path;
}

grid::Cell GridTraversalManager::get_best_starting_cell() {
  visited_cells_ = get_empty_visited_cells();
  grid::Cell best_cell{0, 0};
  uint64_t most_reachable_cells = 0;
  const auto grid_size = grid_->get_size();
  for (decltype(grid_size.real()) real = 0; real < grid_size.real(); ++real) {
    for (decltype(grid_size.imag()) imag = 0; imag < grid_size.imag(); ++imag) {
      const grid::Cell potential_cell{real, imag};
      if (grid_->is_cell_blocked(potential_cell)) {
        continue;
      }

      if (visited_cells_[grid_->cell_to_index(potential_cell)]) {
        continue;
      }

      auto region_cells =
          algorithms::DepthFirstSearch(grid_, potential_cell).discover_region();
      if (region_cells.size() > most_reachable_cells) {
        most_reachable_cells = region_cells.size();
        best_cell = region_cells.top();
      }

      while (!region_cells.empty()) {
        visited_cells_[grid_->cell_to_index(region_cells.top())] = true;
        region_cells.pop();
      }
    }
  }
  return best_cell;
}

std::vector<bool> GridTraversalManager::get_empty_visited_cells() const {
  std::vector<bool> visited_cells;
  visited_cells.resize(static_cast<std::size_t>(grid_->get_size().real()) *
                           static_cast<std::size_t>(grid_->get_size().imag()),
                       false);
  return visited_cells;
}

uint64_t GridTraversalManager::update_path_using_movement_points(
    std::stack<grid::Cell> &&path_to_next_cell, uint64_t movement_points,
    std::stack<grid::Cell> &traversal_path) {
  if (path_to_next_cell.size() - 1 > movement_points) {
    /**
     * @note nearest cell can't be reached, zeroing points so the algorithm
     * stops.
     */
    return 0;
  }

  movement_points -= path_to_next_cell.size() - 1;
  auto current_cell = path_to_next_cell.top();
  assert(traversal_path.top() == current_cell);
  path_to_next_cell.pop();

  while (!path_to_next_cell.empty()) {
    current_cell = path_to_next_cell.top();
    path_to_next_cell.pop();
    visited_cells_[grid_->cell_to_index(current_cell)] = true;
    traversal_path.emplace(std::move(current_cell));
  }

  return movement_points;
}

} // namespace grid_traversal::managers
