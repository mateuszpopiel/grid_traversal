#include "grid/grid.hpp"

#include <algorithm>
#include <cstdlib>

namespace grid_traversal::grid {

bool Grid::is_cell_blocked(const Cell &cell) const {
  return std::ranges::find_if(blocked_squares_,
                              [&cell](const Cell &blocked_cell) {
                                return blocked_cell == cell;
                              }) != blocked_squares_.end();
}

bool Grid::is_cell_within_bounds(const Cell &cell) const {
  return (cell.real() >= 0 && cell.real() < size_.real()) &&
         (cell.imag() >= 0 && cell.imag() < size_.imag());
}

uint64_t Grid::get_cell_cost(const Cell &cell, const Cell &target) const {
  return static_cast<uint64_t>(std::abs(cell.real() - target.real()) +
                               std::abs(cell.imag() - target.imag()));
}

std::size_t CellHash::operator()(const grid::Cell &cell) const noexcept {
  const auto real_hash = std::hash<int64_t>{}(cell.real());
  const auto imag_hash = std::hash<int64_t>{}(cell.imag());
  return real_hash ^ (imag_hash << 1);
}

std::size_t Grid::cell_to_index(const Cell &cell) const {
  return static_cast<std::size_t>(cell.imag() * size_.real() + cell.real());
}

} // namespace grid_traversal::grid
