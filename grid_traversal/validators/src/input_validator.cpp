#include "validators/input_validator.hpp"

#include <fstream>
#include <iostream>

namespace {
bool are_movement_points_valid(const char *arg) {
  try {
    int movement_points = std::stoi(arg);
    return movement_points > 0;
  } catch (const std::invalid_argument &) {
    return false;
  } catch (const std::out_of_range &) {
    return false;
  }
}
} // namespace

namespace grid_traversal::validators {

bool are_program_arguments_valid(int argc, char **argv) {
  if (argc != 3) {
    std::cerr << "Error: Invalid number of arguments"
              << "\nUsage:\n"
              << "\t<path_to_program> <input_file> <movement_points>\n"
              << "Example:\n"
              << "\t" << argv[0] << " input.txt 25\n";
    return false;
  }

  std::ifstream file(argv[1]);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << argv[1] << '\n';
    return false;
  }

  if (!are_movement_points_valid(argv[2])) {
    std::cerr << "Error: Movement points must be a positive integer.\n";
    return false;
  }

  file.close();
  return true;
}

} // namespace grid_traversal::validators
