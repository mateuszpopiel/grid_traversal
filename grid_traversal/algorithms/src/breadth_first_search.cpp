#include "algorithms/breadth_first_search.hpp"
#include "grid/grid.hpp"

#include <optional>
#include <queue>

namespace grid_traversal::algorithms {

BreadthFirstSearch::BreadthFirstSearch(std::shared_ptr<const grid::Grid> grid)
    : grid_(std::move(grid)) {
  if (grid_ == nullptr) {
    throw std::invalid_argument("Invalid grid was provided.");
  }
}

std::optional<grid::Cell> BreadthFirstSearch::find_closest_unvisited_cell(
    const grid::Cell &current_cell, const std::vector<bool> &visited_cells) {
  std::queue<grid::Cell> cells_queue;
  cells_queue.push(current_cell);

  std::vector<bool> discovered_locally_cells;
  discovered_locally_cells.resize(
      static_cast<std::size_t>(grid_->get_size().real()) *
          static_cast<std::size_t>(grid_->get_size().imag()),
      false);
  discovered_locally_cells[grid_->cell_to_index(current_cell)] = true;

  while (!cells_queue.empty()) {
    grid::Cell cell = cells_queue.front();
    if (!visited_cells[grid_->cell_to_index(cell)]) {
      return cell;
    }
    cells_queue.pop();
    explore_all_movements(cell, cells_queue, discovered_locally_cells);
  }
  return std::nullopt;
}

void BreadthFirstSearch::explore_all_movements(
    const grid::Cell &cell, std::queue<grid::Cell> &cells_queue,
    std::vector<bool> &discovered_locally_cells) {
  for (const auto &move : grid::allowed_movements) {
    grid::Cell neighbor = cell + move;
    if (grid_->is_cell_within_bounds(neighbor) &&
        !grid_->is_cell_blocked(neighbor) &&
        !discovered_locally_cells[grid_->cell_to_index(neighbor)]) {
      cells_queue.push(neighbor);
      discovered_locally_cells[grid_->cell_to_index(neighbor)] = true;
    }
  }
}

} // namespace grid_traversal::algorithms
