"""Compare SVGs exactly and CSV samples within native floating-point precision."""
import csv
import math
from pathlib import Path
import sys


def compare(reference, generated):
    expected = {path.name for path in reference.iterdir() if path.is_file()}
    actual = {path.name for path in generated.iterdir() if path.is_file()}
    if expected != actual:
        raise ValueError(f"Asset names differ: {expected ^ actual}")
    for name in sorted(expected):
        left = reference / name
        right = generated / name
        if left.suffix != ".csv":
            if left.read_text(encoding="utf-8") != right.read_text(encoding="utf-8"):
                raise ValueError(f"Generated SVG differs: {name}")
            continue
        with left.open(newline="", encoding="utf-8") as source:
            saved = list(csv.reader(source))
        with right.open(newline="", encoding="utf-8") as source:
            fresh = list(csv.reader(source))
        if not saved or not fresh or saved[0] != fresh[0] or len(saved) != len(fresh):
            raise ValueError(f"CSV schema or row count differs: {name}")
        for row_number, (old_row, new_row) in enumerate(zip(saved[1:], fresh[1:]), 2):
            if len(old_row) != len(saved[0]) or len(new_row) != len(saved[0]):
                raise ValueError(f"CSV column count differs: {name}:{row_number}")
            for old_text, new_text in zip(old_row, new_row):
                old, new = float(old_text), float(new_text)
                if not math.isfinite(old) or not math.isfinite(new):
                    raise ValueError(f"Non-finite CSV sample: {name}:{row_number}")
                if not math.isclose(old, new, rel_tol=0.0, abs_tol=0.0001):
                    raise ValueError(f"CSV sample differs: {name}:{row_number}: {old} vs {new}")
    print("Asset checks passed: exact SVGs and CSV absolute error <= 0.0001.")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("Usage: check_assets.py <reference-directory> <generated-directory>")
    compare(Path(sys.argv[1]), Path(sys.argv[2]))
