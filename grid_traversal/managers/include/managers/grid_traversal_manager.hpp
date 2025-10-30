#pragma once

#include "grid/grid.hpp"

#include <memory>
#include <stack>
#include <vector>

namespace grid_traversal::managers {

class GridTraversalManager {
public:
  GridTraversalManager(std::shared_ptr<const grid::Grid> grid);
  GridTraversalManager() = delete;
  GridTraversalManager(const GridTraversalManager &) = delete;
  GridTraversalManager &operator=(const GridTraversalManager &) = delete;
  GridTraversalManager(GridTraversalManager &&) = delete;
  GridTraversalManager &operator=(GridTraversalManager &&) = delete;
  ~GridTraversalManager() = default;

  /**
   * @brief Build a traversal path by finding the closest unvisited cell with
   * the BFS and finding shortest paths to it with A* for the given starting
   * cell.
   *
   * The algorithm terminates when there are no more cells left to explore or
   * all the movement points are used.
   *
   * @remark The BFS has complexity O(N x M) and A* has complexity O(E + V log
   * V), where E is the number of edges and V is the number of vertices,
   * translating to the grid it is O(N x M + (N x M) log(N x M)). Therefore, in
   * the worst case, the algorithm has a complexity of O(N x M + (N x M) log(N x
   * M)) < O((N x M)^3).
   *
   * @param start_cell The cell from which the traversal starts.
   * @param movement_points The total energy available for traversal.
   * @return A stack of constant grid cells representing the traversal path.
   */
  std::stack<grid::Cell> get_traversal_path(const grid::Cell &start_cell,
                                            const uint64_t movement_points);

  /**
   * @brief Find the best starting cell that can reach the most cells in the
   * grid.
   * @remark In the grid in general there is a cluster that has the most
   * reachable cells. This one will give the best opportunity to traverse the
   * largest area. The DFS algorithm is used to discover the size of each
   * region. The best cell is the one from the largest region.
   * @return Cell with the most potential of covering the largest area.
   */
  grid::Cell get_best_starting_cell();

private:
  std::shared_ptr<const grid::Grid> grid_;
  std::vector<bool> visited_cells_;

  std::vector<bool> get_empty_visited_cells() const;
  uint64_t
  update_path_using_movement_points(std::stack<grid::Cell> &&path_to_next_cell,
                                    uint64_t movement_points,
                                    std::stack<grid::Cell> &traversal_path);
};

} // namespace grid_traversal::managers
