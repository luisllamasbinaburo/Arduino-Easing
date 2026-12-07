"""Compare asset structure and geometry within native floating-point precision."""
import csv
from decimal import Decimal
import math
from pathlib import Path
import re
import sys
import xml.etree.ElementTree as ET

NUMBER = re.compile(r"[-+]?(?:\d*\.\d+|\d+\.?)(?:[eE][-+]?\d+)?")


def compare_svg(left, right):
    def visit(saved, fresh):
        if (saved.tag, saved.text, saved.tail) != (fresh.tag, fresh.text, fresh.tail):
            raise ValueError(f"SVG structure or text differs: {left.name}")
        if saved.attrib.keys() != fresh.attrib.keys() or len(saved) != len(fresh):
            raise ValueError(f"SVG attributes or children differ: {left.name}")
        for key, old in saved.attrib.items():
            new = fresh.attrib[key]
            if saved.tag == "{http://www.w3.org/2000/svg}path" and key == "d":
                if NUMBER.sub("#", old) != NUMBER.sub("#", new):
                    raise ValueError(f"SVG path commands differ: {left.name}")
                for old_token, new_token in zip(NUMBER.findall(old), NUMBER.findall(new)):
                    if abs(Decimal(old_token) - Decimal(new_token)) > Decimal("0.001"):
                        raise ValueError(f"SVG path geometry differs: {left.name}")
            elif old != new:
                raise ValueError(f"SVG style or attribute differs: {left.name}:{key}")
        for old_child, new_child in zip(saved, fresh):
            visit(old_child, new_child)

    visit(ET.parse(left).getroot(), ET.parse(right).getroot())


def compare(reference, generated):
    expected = {path.name for path in reference.iterdir() if path.is_file()}
    actual = {path.name for path in generated.iterdir() if path.is_file()}
    if expected != actual:
        raise ValueError(f"Asset names differ: {expected ^ actual}")
    for name in sorted(expected):
        left = reference / name
        right = generated / name
        if left.suffix != ".csv":
            compare_svg(left, right)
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
    print("Asset checks passed: SVG structure exact, path error <= 0.001 px, CSV error <= 0.0001.")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("Usage: check_assets.py <reference-directory> <generated-directory>")
    compare(Path(sys.argv[1]), Path(sys.argv[2]))
