#!/usr/bin/env python3
"""Read-only checks of the supplied tables and, optionally, a numerical replay."""

import argparse
import gzip
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from run import CXX, ROOT
from summarize import check, summarize, timings


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--replay", type=Path, help="folder from run.py profile or all")
    parser.add_argument("--data-only", action="store_true", help="skip the C++ witness")
    args = parser.parse_args()
    archive = ROOT / "results"
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp)
        for name in ("ranks.csv.gz", "timings.csv"):
            shutil.copyfile(archive / name, out / name)
        expected = summarize(out)
        timings(out, expected)
        if not args.data_only:
            exe = out / "witness"
            subprocess.run(
                [CXX, "-std=c++20", "-O2", ROOT / "witness.cpp", "-o", exe], check=True
            )
            (out / "witness.csv").write_bytes(subprocess.check_output([exe]))
        for table in sorted(out.glob("*.csv")):
            if table.name != "timings.csv":
                check(table.read_bytes() == (archive / table.name).read_bytes(), table.name)
        print("Archived summary tables agree.")
        paper = ROOT.parent / "Paper"
        if paper.is_dir():
            tex = paper / "appendices" / "c-data.tex"
            generated = subprocess.check_output(
                [sys.executable, "-B", ROOT / "paper.py", out]
            )
            check(generated == tex.read_bytes(), f"fragment differs from {tex}")
            print("The figure and table data agree with the paper.")
        if args.replay:
            with (
                gzip.open(archive / "ranks.csv.gz", "rb") as a,
                gzip.open(args.replay / "ranks.csv.gz", "rb") as b,
            ):
                check(a.read() == b.read(), "replayed rank trajectories differ")
            print("The replay agrees on every rank.")
            if (args.replay / "timings.csv").exists():
                shutil.copyfile(args.replay / "timings.csv", out / "timings.csv")
                timings(out, expected)


if __name__ == "__main__":
    main()
