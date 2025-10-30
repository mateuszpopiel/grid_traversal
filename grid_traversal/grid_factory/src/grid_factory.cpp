#include "grid_factory/grid_factory.hpp"
#include "grid/grid.hpp"

#include <fstream>

namespace grid_traversal::grid_factory {

std::optional<std::shared_ptr<const grid::Grid>>
GridFactory::build_grid(const std::string_view &filename) {
  std::ifstream file(filename.data());
  if (!file) {
    return std::nullopt;
  }

  int64_t rows, cols;
  file >> rows >> cols;
  grid::Cell size(rows, cols);

  std::vector<grid::Cell> blocked_squares;
  while (file) {
    int64_t x, y;
    file >> x >> y;
    grid::Cell cell(x, y);
    if (cell.real() < size.real() && cell.imag() < size.imag()) {
      blocked_squares.emplace_back(cell);
    }
  }

  return std::make_shared<const grid::Grid>(size, std::move(blocked_squares));
}

} // namespace grid_traversal::grid_factory
