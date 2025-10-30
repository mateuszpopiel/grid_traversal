#!/usr/bin/env python3

import argparse
import random
import sys
from pathlib import Path
from typing import Iterable, Optional, Sequence, Set, Tuple


Cell = Tuple[int, int]
PROBABILITY_OF_BLOCKING_CELL = 0.1


def _parse_args() -> argparse.Namespace:
	parser = argparse.ArgumentParser(
		description="Generate a grid file accepted by the C++ solver."
	)
	parser.add_argument("--width", type=int, help="Number of columns")
	parser.add_argument("--height", type=int, help="Number of rows")
	parser.add_argument("--output", type=Path, help="Target file path")
	parser.add_argument(
		"--mode",
		choices=("random", "manual"),
		help="How to select blocked cells",
	)
	parser.add_argument(
		"--blocked-count",
		type=int,
		help="Random mode: number of blocked cells",
	)
	parser.add_argument(
		"--blocked-cell",
		action="append",
		help="Manual mode: row,col specification (0-indexed); repeatable",
	)
	return parser.parse_args()


def _prompt_int(message: str, minimum: int = 0, maximum: Optional[int] = None) -> int:
	while True:
		raw = input(message).strip()
		try:
			value = int(raw)
		except ValueError:
			print("Please enter an integer.")
			continue
		if value < minimum:
			print(f"Value must be at least {minimum}.")
			continue
		if maximum is not None and value > maximum:
			print(f"Value must be at most {maximum}.")
			continue
		return value


def _prompt_mode() -> str:
	while True:
		raw = input("Choose blocked-cell mode [random/manual]: ").strip().lower()
		if raw in {"random", "manual"}:
			return raw
		print("Please answer with 'random' or 'manual'.")


def _parse_cell(value: str) -> Cell:
	parts = value.split(",")
	if len(parts) != 2:
		raise ValueError
	return int(parts[0].strip()), int(parts[1].strip())


def _prompt_manual_cells(height: int, width: int) -> Set[Cell]:
	print(
		"Enter blocked cells as row,col pairs (0-indexed). "
		"Submit an empty line when finished."
	)
	cells: Set[Cell] = set()
	while True:
		raw = input("Blocked cell: ").strip()
		if not raw:
			return cells
		try:
			cell = _parse_cell(raw)
		except ValueError:
			print("Invalid format. Use row,col (e.g., 2,3).")
			continue
		if not _is_cell_in_bounds(cell, height, width):
			print("Cell out of bounds; ignoring.")
			continue
		cells.add(cell)


def _collect_manual_cells(
	raw_cells: Optional[Sequence[str]], height: int, width: int
) -> Set[Cell]:
	if raw_cells:
		parsed: Set[Cell] = set()
		for entry in raw_cells:
			try:
				cell = _parse_cell(entry)
			except ValueError:
				print(f"Skipping malformed cell specification: {entry}")
				continue
			if not _is_cell_in_bounds(cell, height, width):
				print(f"Skipping out-of-bounds cell: {entry}")
				continue
			parsed.add(cell)
		return parsed
	return _prompt_manual_cells(height, width)


def _collect_random_cells(
	total_cells: int,
	height: int,
	width: int,
	blocked_count: Optional[int]
) -> Set[Cell]:
	rng = random.Random()

	probability = PROBABILITY_OF_BLOCKING_CELL
	if blocked_count is not None:
		if blocked_count < 0 or blocked_count > total_cells:
			raise ValueError("Blocked cell count must be within grid bounds.")
		all_cells = [(r, c) for r in range(height) for c in range(width)]
		return set(rng.sample(all_cells, blocked_count))

	cells: Set[Cell] = set()
	for row in range(height):
		for col in range(width):
			if rng.random() < probability:
				cells.add((row, col))
	return cells


def _is_cell_in_bounds(cell: Cell, height: int, width: int) -> bool:
	row, col = cell
	return 0 <= row < height and 0 <= col < width


def _ensure_dimensions(args: argparse.Namespace) -> Tuple[int, int]:
	width = args.width if args.width and args.width > 0 else None
	height = args.height if args.height and args.height > 0 else None

	if width is None:
		width = _prompt_int("Grid width (columns): ", minimum=1)
	if height is None:
		height = _prompt_int("Grid height (rows): ", minimum=1)
	return height, width


def _resolve_mode(args: argparse.Namespace) -> str:
	if args.mode:
		return args.mode
	return _prompt_mode()


def _determine_output_path(
	args: argparse.Namespace, height: int, width: int
) -> Path:
	if args.output:
		return args.output

	base_dir = Path(__file__).resolve().parent.parent / "resources"
	base_dir.mkdir(parents=True, exist_ok=True)

	candidate = base_dir / f"grid_{height}x{width}.txt"
	if not candidate.exists():
		return candidate

	index = 1
	while True:
		candidate = base_dir / f"grid_{height}x{width}_{index}.txt"
		if not candidate.exists():
			return candidate
		index += 1


def _write_grid(path: Path, height: int, width: int, blocked_cells: Iterable[Cell]) -> None:
	ordered = sorted(blocked_cells)
	with path.open("w", encoding="ascii") as handle:
		handle.write(f"{height} {width}\n")
		for row, col in ordered:
			handle.write(f"{row} {col}\n")


def main() -> int:
	args = _parse_args()
	height, width = _ensure_dimensions(args)
	mode = _resolve_mode(args)
	total_cells = height * width

	try:
		if mode == "manual":
			blocked = _collect_manual_cells(args.blocked_cell, height, width)
		else:
			blocked = _collect_random_cells(
				total_cells,
				height,
				width,
				args.blocked_count
			)
	except ValueError as exc:
		print(f"Error: {exc}")
		return 1

	output_path = _determine_output_path(args, height, width)
	output_path.parent.mkdir(parents=True, exist_ok=True)
	_write_grid(output_path, height, width, blocked)

	print(
		"Grid saved to",
		output_path,
		f"(blocked cells: {len(blocked)}/{total_cells})",
	)
	return 0


if __name__ == "__main__":
	sys.exit(main())

