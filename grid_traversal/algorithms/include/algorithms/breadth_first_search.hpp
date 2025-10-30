#pragma once

#include "grid/grid.hpp"

#include <memory>
#include <optional>
#include <queue>

namespace grid_traversal::algorithms {

class BreadthFirstSearch {
public:
  BreadthFirstSearch(std::shared_ptr<const grid::Grid> grid);
  BreadthFirstSearch() = delete;
  BreadthFirstSearch(const BreadthFirstSearch &) = delete;
  BreadthFirstSearch &operator=(const BreadthFirstSearch &) = delete;
  BreadthFirstSearch(BreadthFirstSearch &&) = delete;
  BreadthFirstSearch &operator=(BreadthFirstSearch &&) = delete;
  ~BreadthFirstSearch() = default;

  std::optional<grid::Cell>
  find_closest_unvisited_cell(const grid::Cell &current_cell,
                              const std::vector<bool> &visited_cells);

private:
  std::shared_ptr<const grid::Grid> grid_;

  void explore_all_movements(const grid::Cell &cell,
                             std::queue<grid::Cell> &cells_queue,
                             std::vector<bool> &discovered_locally_cells);
};

} // namespace grid_traversal::algorithms
