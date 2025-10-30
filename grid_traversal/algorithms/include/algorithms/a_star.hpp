#pragma once

#include "grid/grid.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <queue>
#include <stack>
#include <unordered_map>

namespace grid_traversal::algorithms {

/**
 * @brief A* pathfinding algorithm implementation. It takes a constant grid
 * configuration that cannot be changed.
 */
class AStar {
public:
  AStar(std::shared_ptr<const grid::Grid> grid, grid::Cell start,
        grid::Cell goal);
  AStar() = delete;
  AStar(const AStar &) = delete;
  AStar &operator=(const AStar &) = delete;
  AStar(AStar &&) = delete;
  AStar &operator=(AStar &&) = delete;
  ~AStar() = default;

  std::optional<std::stack<grid::Cell>> find_shortest_path();

private:
  std::shared_ptr<const grid::Grid> grid_;
  grid::Cell start_;
  grid::Cell goal_;

  std::unordered_map<grid::Cell, uint64_t, grid::CellHash> g_costs_;
  std::unordered_map<grid::Cell, grid::Cell, grid::CellHash> came_from_;

  struct Node {
    grid::Cell cell;
    uint64_t cost;
    uint64_t estimated_total_cost;

    bool operator>(const Node &other) const;
  };

  std::priority_queue<Node, std::vector<Node>, std::greater<Node>> nodes_queue_;

  void update_queue_with_neighbors(const Node &current_node);
  std::stack<grid::Cell> reconstruct_path() const;
  std::vector<grid::Cell> get_neighbors(const grid::Cell &cell) const;
};

} // namespace grid_traversal::algorithms
