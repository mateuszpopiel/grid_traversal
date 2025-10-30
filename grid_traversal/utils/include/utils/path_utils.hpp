#pragma once

#include "grid/grid.hpp"

#include <stack>

namespace grid_traversal::utils {

void print_path(std::stack<grid::Cell> &&path);

} // namespace grid_traversal::utils
