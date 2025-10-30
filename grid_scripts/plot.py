#!/usr/bin/env python3

import argparse
import re
import subprocess
from pathlib import Path
from typing import Iterable, List, Optional, Set, Tuple

import matplotlib.pyplot as plt
from matplotlib.colors import ListedColormap

Cell = Tuple[int, int]


def _parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Plot a grid definition file.")
    parser.add_argument("grid_file", type=Path, help="Path to grid text file")
    parser.add_argument(
        "--save",
        type=Path,
        help="Optional path to save the generated figure (PNG, PDF, etc.)",
    )
    parser.add_argument(
        "--no-show",
        action="store_true",
        help="Do not open an interactive window; useful when only saving",
    )
    parser.add_argument(
        "--with-path",
        action="store_true",
        help="Run the grid_traversal solver and overlay its path",
    )
    parser.add_argument(
        "--movement-points",
        type=int,
        help="Number of movement points available for the solver",
    )
    return parser.parse_args()


def _load_grid(path: Path) -> Tuple[int, int, Set[Cell]]:
    with path.open("r", encoding="ascii") as handle:
        header = handle.readline().strip()
        parts = header.split()
        if len(parts) != 2:
            raise ValueError("First line must contain exactly two integers: width height.")

        width, height = map(int, parts)
        blocked: Set[Cell] = set()
        for line in handle:
            line = line.strip()
            if not line:
                continue
            coords = line.split()
            if len(coords) != 2:
                continue
            x, y = map(int, coords)
            if 0 <= x < width and 0 <= y < height:
                blocked.add((y, x))

    return width, height, blocked


def _grid_to_matrix(width: int, height: int, blocked: Iterable[Cell]) -> List[List[int]]:
    matrix = [[0 for _ in range(width)] for _ in range(height)]
    for row, col in blocked:
        matrix[row][col] = 1
    return matrix


def _collect_path_from_solver(grid_file: Path, movement_points: int) -> List[Cell]:
    repo_root = Path(__file__).resolve().parent.parent
    executable = repo_root / "grid_traversal" / "build" / "grid_traversal"
    if not executable.exists():
        raise FileNotFoundError(
            f"Executable not found at {executable}. Build the project before using --with-path."
        )

    result = subprocess.run(
        [str(executable), str(grid_file), str(movement_points)],
        capture_output=True,
        text=True,
        check=False,
    )
    if result.returncode != 0:
        stderr = result.stderr.strip() or result.stdout.strip()
        raise RuntimeError(f"Solver exited with code {result.returncode}: {stderr}")

    pattern = re.compile(r"\((\d+),\s*(\d+)\)")
    path: List[Cell] = []
    for match in pattern.finditer(result.stdout):
        x_str, y_str = match.groups()
        path.append((int(y_str), int(x_str)))

    if not path:
        raise ValueError("Solver output did not contain any coordinates to plot.")

    print("Path:", " ".join(f"({col}, {row})" for row, col in path))
    return path


def _overlay_path(matrix: List[List[int]], path: Iterable[Cell]) -> None:
    for row, col in path:
        if 0 <= row < len(matrix) and 0 <= col < len(matrix[0]):
            matrix[row][col] = 2


def _plot_grid(
    width: int,
    height: int,
    matrix: List[List[int]],
    path: Optional[List[Cell]] = None,
) -> None:
    _, ax = plt.subplots(figsize=(6, 6))

    cmap = ListedColormap(
        [
            [1.0, 1.0, 1.0],
            [0.7, 0.7, 0.7],
        ]
    )

    if path:
        cmap = ListedColormap(
            [
                [1.0, 1.0, 1.0],
                [0.7, 0.7, 0.7],
                [0.2, 0.4, 0.9],
            ]
        )

    ax.imshow(matrix, cmap=cmap, origin="upper")

    ax.set_xticks(range(width))
    ax.set_yticks(range(height))
    ax.set_xticklabels([str(x) for x in range(width)])
    ax.set_yticklabels([str(y) for y in range(height)])

    ax.set_xlabel("x (column)")
    ax.set_ylabel("y (row)")
    ax.set_title(f"Grid {width}x{height}")

    ax.set_xticks([x - 0.5 for x in range(1, width)], minor=True)
    ax.set_yticks([y - 0.5 for y in range(1, height)], minor=True)
    ax.grid(which="both", color="lightgray", linewidth=0.5)
    ax.grid(which="minor", color="lightgray", linewidth=0.5)

    ax.set_xlim(-0.5, width - 0.5)
    ax.set_ylim(height - 0.5, -0.5)

    plt.tight_layout()


def main() -> int:
    args = _parse_args()
    width, height, blocked = _load_grid(args.grid_file)
    matrix = _grid_to_matrix(width, height, blocked)

    path: Optional[List[Cell]] = None
    if args.with_path:
        assert args.movement_points is not None, "--movement_points must be provided when using --with-path"
        path = _collect_path_from_solver(args.grid_file, args.movement_points)
        _overlay_path(matrix, path)

    _plot_grid(width, height, matrix, path)

    if args.save:
        args.save.parent.mkdir(parents=True, exist_ok=True)
        plt.savefig(args.save, bbox_inches="tight")
        print(f"Saved plot to {args.save}")

    if not args.no_show:
        plt.show()
    else:
        plt.close('all')

    return 0


if __name__ == "__main__":
    raise SystemExit(main())

