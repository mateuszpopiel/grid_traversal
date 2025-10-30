#pragma once

#include <array>
#include <complex>
#include <cstdint>
#include <vector>

namespace grid_traversal::grid {

using Cell = std::complex<int64_t>;

struct CellHash {
  std::size_t operator()(const grid::Cell &cell) const noexcept;
};

/**
 * @brief A class that represents the grid. The grid construction should have:
 *    - configurable rows,
 *    - columns,
 *    - blocked squares.
 * Once the grid has been constructed, you may not change the grid configuration
 * throughout its lifetime.
 */
class Grid {
public:
  Grid(const Cell &size, std::vector<Cell> &&blocked_squares)
      : size_(size), blocked_squares_(std::move(blocked_squares)) {}

  bool is_cell_blocked(const Cell &cell) const;
  bool is_cell_within_bounds(const Cell &cell) const;
  uint64_t get_cell_cost(const Cell &cell, const Cell &target) const;
  Cell get_size() const { return size_; }

  /**
   * @brief It is useful to store cells as std::vector<bool>, The
   * `cell_to_index` method provides a convinient way of mapping a 2D cell
   * coordinate to a 1D index.
   * @param cell The grid cell to convert.
   * @return The corresponding 1D index.
   */
  std::size_t cell_to_index(const Cell &cell) const;

private:
  const Cell size_;
  std::vector<Cell> blocked_squares_;
};

inline constexpr std::array<Cell, 4> allowed_movements = {
    Cell(1, 0), Cell(-1, 0), Cell(0, 1), Cell(0, -1)};

} // namespace grid_traversal::grid
