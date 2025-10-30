#pragma once

#include "grid/grid.hpp"

#include <cstddef>
#include <memory>
#include <stack>
#include <vector>

namespace grid_traversal::algorithms {

class DepthFirstSearch {
public:
  DepthFirstSearch(std::shared_ptr<const grid::Grid> grid,
                   grid::Cell start_cell);
  DepthFirstSearch() = delete;
  DepthFirstSearch(const DepthFirstSearch &) = delete;
  DepthFirstSearch &operator=(const DepthFirstSearch &) = delete;
  DepthFirstSearch(DepthFirstSearch &&) = delete;
  DepthFirstSearch &operator=(DepthFirstSearch &&) = delete;
  ~DepthFirstSearch() = default;

  /**
   * @brief Discover all reachable cells from the start cell using Depth-First
   * Search.
   * @remark Algorithm complexity is O(N x M), where N x M is the grid size.
   * @return A stack of constant grid cells representing the discovered region.
   */
  std::stack<grid::Cell> discover_region();

private:
  std::shared_ptr<const grid::Grid> grid_;
  const grid::Cell start_cell_;
  std::vector<bool> visited_cells_;

  void add_cell_neighbors_to_stack(const grid::Cell &cell,
                                   std::stack<grid::Cell> &cells_stack);
};

} // namespace grid_traversal::algorithms
