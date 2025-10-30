#include "algorithms/depth_first_search.hpp"

#include <algorithm>
#include <cassert>

namespace grid_traversal::algorithms {

DepthFirstSearch::DepthFirstSearch(std::shared_ptr<const grid::Grid> grid,
                                   grid::Cell start_cell)
    : grid_(std::move(grid)), start_cell_(std::move(start_cell)) {
  if (grid_ == nullptr) {
    throw std::invalid_argument("Invalid grid was provided.");
  }
  visited_cells_.resize(static_cast<std::size_t>(grid_->get_size().real()) *
                            static_cast<std::size_t>(grid_->get_size().imag()),
                        false);
}

std::stack<grid::Cell> DepthFirstSearch::discover_region() {
  assert(grid_ != nullptr);
  assert(grid_->get_size().real() * grid_->get_size().imag() > 0);

  std::ranges::fill(visited_cells_, false);

  std::stack<grid::Cell> cells_to_visit;
  std::stack<grid::Cell> region_cells;

  cells_to_visit.push(start_cell_);
  visited_cells_[grid_->cell_to_index(start_cell_)] = true;
  while (!cells_to_visit.empty()) {
    grid::Cell current_cell = cells_to_visit.top();
    cells_to_visit.pop();
    region_cells.push(current_cell);

    add_cell_neighbors_to_stack(current_cell, cells_to_visit);
  }

  return region_cells;
}

void DepthFirstSearch::add_cell_neighbors_to_stack(
    const grid::Cell &cell, std::stack<grid::Cell> &cells_stack) {
  for (const auto &move : grid::allowed_movements) {
    grid::Cell neighbor_cell = cell + move;
    if (!grid_->is_cell_within_bounds(neighbor_cell) ||
        grid_->is_cell_blocked(neighbor_cell)) {
      continue;
    }
    const auto neighbor_index = grid_->cell_to_index(neighbor_cell);
    if (visited_cells_[neighbor_index]) {
      continue;
    }
    visited_cells_[neighbor_index] = true;
    cells_stack.push(neighbor_cell);
  }
}

} // namespace grid_traversal::algorithms
