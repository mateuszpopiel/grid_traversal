#include "algorithms/a_star.hpp"
#include "grid/grid.hpp"

#include <vector>

namespace grid_traversal::algorithms {

AStar::AStar(std::shared_ptr<const grid::Grid> grid, grid::Cell start,
             grid::Cell goal)
    : grid_(std::move(grid)), start_(std::move(start)), goal_(std::move(goal)) {
  nodes_queue_.push(Node{start_, 0, grid_->get_cell_cost(start_, goal_)});
}

std::optional<std::stack<grid::Cell>> AStar::find_shortest_path() {
  Node current_node = nodes_queue_.top();
  g_costs_[start_] = 0;

  while (!nodes_queue_.empty()) {
    current_node = nodes_queue_.top();
    if (current_node.cell == goal_) {
      return reconstruct_path();
    }

    nodes_queue_.pop();
    update_queue_with_neighbors(current_node);
  }
  return std::nullopt;
}

void AStar::update_queue_with_neighbors(const Node &current_node) {
  for (grid::Cell neighbor_cell : get_neighbors(current_node.cell)) {
    uint64_t tentative_cost = current_node.cost + 1;
    if (g_costs_.find(neighbor_cell) == g_costs_.end() ||
        tentative_cost < g_costs_[neighbor_cell]) {
      g_costs_[neighbor_cell] = tentative_cost;
      came_from_[neighbor_cell] = current_node.cell;
      nodes_queue_.push(
          Node{neighbor_cell, tentative_cost,
               tentative_cost + grid_->get_cell_cost(neighbor_cell, goal_)});
    }
  }
}

std::vector<grid::Cell> AStar::get_neighbors(const grid::Cell &cell) const {
  std::vector<grid::Cell> neighbors;
  for (const auto &move : grid::allowed_movements) {
    grid::Cell neighbor_cell = cell + move;
    if (grid_->is_cell_within_bounds(neighbor_cell) &&
        !grid_->is_cell_blocked(neighbor_cell)) {
      neighbors.push_back(neighbor_cell);
    }
  }
  return neighbors;
}

bool AStar::Node::operator>(const Node &other) const {
  return estimated_total_cost > other.estimated_total_cost;
}

std::stack<grid::Cell> AStar::reconstruct_path() const {
  std::stack<grid::Cell> path;
  grid::Cell current_cell = goal_;
  while (current_cell != start_) {
    path.push(current_cell);
    current_cell = came_from_.at(current_cell);
  }
  path.push(start_);
  return path;
}

} // namespace grid_traversal::algorithms
