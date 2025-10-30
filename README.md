# Grid traversal

## Introduction

Project created to complete the task given by the [*Is-Wireless*](https://www.is-wireless.com) company.

## Task description

Find a path that will traverse unblocked squares in a grid, and that has the highest coverage of the grid.

### Input Data

Given an NxM grid with blocked and unblocked squares and a maximum number of movement points, you are to find a path that will traverse the highest number of unique, unblocked squares.

Example:
https://drive.google.com/file/d/1eGWZ34F-2FGlX6IWeU5vyQdWIsMmIexR/view?usp=sharing

### Rules

- You are allowed to backtrack over previously visited squares.
- A visited square is counted as a single unique square, no matter how many times you backtrack over it.
- Movement is only allowed one square to the North, East, West or South directions. Diagonal movement is not possible.
- Each movement will cost one movement point. Note that for a given number of movement points, there can be more than one possible solution.
- The solution might start on any square, and not necessarily the top left square.
- Black squares represent blocked squares. You cannot travel to or jump over blocked squares.

### Requirements

1. Create a class for the grid. The grid construction should have configurable rows, columns, and blocked squares. Once the grid has been constructed, you may not change the grid configuration throughout its lifetime.
2. Create a method that will solve for the path and print it.
3. The method should accept the number of movement points.
4. The output should consist of the sequential list of coordinates that should be followed to traverse the grid, and the final number of unique squares that were visited.
5. If there are multiple solutions, you only need to print out one solution.
6. Time complexity should be (NxM)^3 or better.
7. Ensure proper construction and destruction of any objects.
8. Make sure that your submitted code compiles with g++.
9. Provide sample inputs and outputs of your program.

### Example solution

With a grid from the inputs examples, we are asked to find a solution for 25 movement points. The program can print out the following solution:
(1,1), (1,2), (1,3), (1,4), (1,5), (1,6), (1,7), (1,8), (2,8), (2,7), (2,6), (3,6), (3,7), (3,8), (4,8), (4,7), (4,6), (4,5), (5,5), (5,6), (5,7), (5,8), (6,8), (7,8), (8,8), 25

Example:
https://drive.google.com/file/d/1O9HY1caG26mfnqxBVGxuaF-iKZF1Mu7m/view?usp=sharing

## Solution

The repository contains:
- grid_scripts/: Python scripts to generate input data and visualize the output path on the grid.
- grid_traversal/: C++ source code implementing the solution.
- resources/: Sample input files containing grid configurations.

The solution program was built as the cmake project. To compile it run:

```bash
$ cd grid_traversal
$ cmake --preset grid_traversal && cmake --build --preset grid_traversal
```

To run the program it is necessary to provide the path to the grid configuration file and the number of movements points. For example;

```bash
$ ./build/grid_traversal/grid_traversal_solver ../resources/grid_5x5.txt 12
```

This will run the program with the grid configuration stored in the `resources/grid_5x5.txt` and it will try to find the best traversal path with 12 movement points. As the output, the program will print the list of coordinates representing the path and the total number of unique cells visited. For example:

```
(0, 4) (0, 3) (1, 3) (2, 3) (2, 4) (3, 4)
```

### Solution description

The solution is implemented in C++ and it uses three search algorithms: Depth-First Search (DFS), Breadth-First Search (BFS), and A* search algorithm. The `GridTraversalManager` class is responsible for building the traversal path. It first identifies the best starting cell using DFS to find the largest connected region of unblocked cells. Then, it repeatedly uses BFS to locate the nearest unvisited cell and A* to compute the shortest path to that cell, appending the path to the traversal sequence until all movement points are used or no more cells can be visited. The repository is structured in the following way:

```
grid_traversal
├── algorithms
│   ├── CMakeLists.txt
│   ├── include
│   │   └── algorithms
│   │       ├── a_star.hpp
│   │       ├── breadth_first_search.hpp
│   │       └── depth_first_search.hpp
│   └── src
│       ├── a_star.cpp
│       ├── breadth_first_search.cpp
│       └── depth_first_search.cpp
├── CMakeLists.txt
├── CMakePresets.json
├── grid
│   ├── CMakeLists.txt
│   ├── include
│   │   └── grid
│   │       └── grid.hpp
│   └── src
│       └── grid.cpp
├── grid_factory
│   ├── CMakeLists.txt
│   ├── include
│   │   └── grid_factory
│   │       └── grid_factory.hpp
│   └── src
│       └── grid_factory.cpp
├── main.cpp
├── managers
│   ├── CMakeLists.txt
│   ├── include
│   │   └── managers
│   │       └── grid_traversal_manager.hpp
│   └── src
│       └── grid_traversal_manager.cpp
├── utils
│   ├── CMakeLists.txt
│   ├── include
│   │   └── utils
│   │       └── path_utils.hpp
│   └── src
│       └── path_utils.cpp
└── validators
    ├── CMakeLists.txt
    ├── include
    │   └── validators
    │       └── input_validator.hpp
    └── src
        └── input_validator.cpp
```

For the convenience the CMake presets are provided so it is easier to compile the project. Most interesting project part is in `algorithms/` and `managers/` directories as it is where the solution logic is implemeented. The rest is just the grid handling and some helpers.

### Grid scripts

The `grid_scripts/` directory contains Python scripts to generate grid configurations and visualize the output path on the grid.

### Generating grid configurations

To generate a grid configuration, run the `generate.py` script. It support the `-h/--help` flag to see all available options.

```bash
cd grid_scripts
python3 generate.py -h
```

This will display the help message with all available options for generating grid configurations.

```bash
usage: generate.py [-h] [--width WIDTH] [--height HEIGHT] [--output OUTPUT] [--mode {random,manual}]
                   [--blocked-count BLOCKED_COUNT] [--blocked-cell BLOCKED_CELL]

Generate a grid file accepted by the C++ solver.

optional arguments:
  -h, --help            show this help message and exit
  --width WIDTH         Number of columns
  --height HEIGHT       Number of rows
  --output OUTPUT       Target file path
  --mode {random,manual}
                        How to select blocked cells
  --blocked-count BLOCKED_COUNT
                        Random mode: number of blocked cells
  --blocked-cell BLOCKED_CELL
                        Manual mode: row,col specification (0-indexed); repeatable
```

Example usage:

```bash
cd grid_scripts
python3 generate.py --width 10 --height 10 --mode random --blocked-count 20
```

### Visualizing the grid

To visualize the grid and the path found, run the `plot.py` script. It support the `-h/--help` flag to see all available options.

```bash
cd grid_scripts
python3 plot.py -h
```

The most important option is the `--with-path` one as it runs the `grid_traversal` binary and shows the solution on the grid. One can first check the empty grid with the obstacles generated from the `generate.py` script and then run the visualization with the path.

```bash
python3 plot.py ../resources/grid_5x5.txt
python3 plot.py ../resources/grid_5x5.txt --with-path --movement-points 7
```

### Prepared examples

Some example grid configurations with their solutions are provided in the `resources/` directory. For `grid_3x3.txt` no output is provided. Another edge case is the `grid_6x6_disconnected.txt`, for which only available sector is traversed. The `grid_5x5.txt` shows, that the movement is only allowed in four main directions, but also that the most optimal path is selected, not only the top-left one. There is also a larger grid provided in the `grid_100x100.txt` file.
