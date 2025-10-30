#include "utils/path_utils.hpp"

#include <iostream>

namespace grid_traversal::utils {

void print_path(std::stack<grid::Cell> &&path) {
  while (!path.empty()) {
    const auto &cell = path.top();
    std::cout << "(" << cell.real() << ", " << cell.imag() << ") ";
    path.pop();
  }
  std::cout << "\n";
}

} // namespace grid_traversal::utils
