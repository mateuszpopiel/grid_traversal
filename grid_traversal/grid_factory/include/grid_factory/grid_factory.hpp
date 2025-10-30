#pragma once

#include "grid/grid.hpp"

#include <memory>
#include <optional>
#include <string_view>

namespace grid_traversal::grid_factory {

/** @brief A factory class that is responsible for creating a grid instance
 *  from a file.
 *
 * @remark The file format is as follows:
 *   - The first line contains two integers, representing the number of
 *     rows and columns.
 *   - The following lines contain pairs of integers, each representing
 *     the coordinates of a blocked cell.
 */
class GridFactory {
public:
  static std::optional<std::shared_ptr<const grid::Grid>>
  build_grid(const std::string_view &filename);
};

} // namespace grid_traversal::grid_factory
