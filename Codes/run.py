#!/usr/bin/env python3
"""Generate the data for Appendix C. No Python packages are required."""

import argparse
import gzip
import io
import os
import platform
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CXX = os.environ.get("CXX", "c++")
FLAGS = ["-std=c++20", "-O3", "-march=native", "-Wall", "-Wextra"]
TIMED = (16, 32, 64, 128, 256)
FIELDS = (2, 3, 5, 17, 101)
SIZES = sorted({n + i for n in range(8, 257, 8) for i in (0, 1) if n + i <= 256})
HEADER = "panel,p,r,s,m_max,seed,draw,d,h,order,powers,both\n"


def rows(p, m, both):
    if both:
        u = (m - 1) // p
        return ((m - 1) * (m - 2) - u * (u - 1)) // 2
    return sum(t - t // p for t in range(1, m - 1))


def first(p, target, both):
    m = 2
    while rows(p, m, both) < target:
        m += 1
    return m


def design():
    # Each tuple gives panel, p, r, s, maximum precision, batch size, seed.
    for j in range(32):
        for s in (1, 2, 4, 7):
            yield "blocks", 2, 91, s, 22, 256, 279171727 + 1000033 * s + 7919 * j
    for p in FIELDS:
        # The two tests coincide at the target over 17 and 101. Reuse the draws.
        for r in sorted({1 + rows(p, 12, b) for b in (False, True)}):
            for j in range(32):
                yield "fields", p, r, 1, 13, 256, 400000000 + 100000 * p + 100 * r + j
    for j in range(4):
        for r in SIZES:
            yield "sizes", 2, r, 1, first(2, r - 1, False) + 2, 64, 500000000 + 100 * r + j


def generate(exe, batch):
    panel, p, r, s, stop, n, seed = batch
    cmd = [exe, "profile", *map(str, batch[1:])]
    text = subprocess.check_output(cmd, text=True)
    output = io.StringIO()
    count = 0
    for i, line in enumerate(text.splitlines()):
        draw, d, h, order, *ranks = line.split(",")
        if int(draw) != i or len(ranks) != 2 * (stop - 2):
            raise RuntimeError("incomplete rank profile")
        a, b = " ".join(ranks[::2]), " ".join(ranks[1::2])
        output.write(f"{panel},{p},{r},{s},{stop},{seed},{i},{d},{h},{order},{a},{b}\n")
        count += 1
    if count != n:
        raise RuntimeError("incomplete batch")
    return output.getvalue().encode("ascii")


def profile(exe, directory, workers):
    jobs = list(design())
    if len({b[-1] for b in jobs}) != len(jobs):
        raise RuntimeError("repeated seed")
    with tempfile.TemporaryDirectory(dir=directory) as tmp:
        target = Path(tmp) / "ranks.csv.gz"
        with (
            ThreadPoolExecutor(max_workers=workers) as pool,
            gzip.GzipFile(target, "wb", compresslevel=6, mtime=0) as out,
        ):
            out.write(HEADER.encode("ascii"))
            for i, batch in enumerate(pool.map(lambda b: generate(exe, b), jobs), 1):
                out.write(batch)
                if i % 64 == 0 or i == len(jobs):
                    print(f"Completed {i} of {len(jobs)} batches", flush=True)
        target.replace(directory / target.name)


def timings(exe, directory):
    # No other workers run during timing. Use the first 31 draws at each size.
    header = "r,d,draw,repeat,position,both,m,success,ns\n"
    result = [header]
    for panel, p, r, s, stop, _, seed in design():
        if panel == "sizes" and r in TIMED and seed % 100 == 0:
            cmd = [exe, "time", *map(str, (p, r, s, stop, 31, seed))]
            result.append(subprocess.check_output(cmd, text=True))
            print(f"Timed r={r}", flush=True)
    if len(result) != 1 + len(TIMED):
        raise RuntimeError("timing design")
    cpu = platform.processor() or platform.machine()
    info = Path("/proc/cpuinfo")
    if info.exists():
        for line in info.read_text().splitlines():
            if line.startswith("model name"):
                cpu = line.split(":", 1)[1].strip()
                break
    compiler = subprocess.check_output([CXX, "--version"], text=True).splitlines()[0]
    affinity = (
        sorted(os.sched_getaffinity(0)) if hasattr(os, "sched_getaffinity") else "unknown"
    )
    (directory / "machine.txt").write_text(
        f"{cpu}\n{platform.system()} {platform.machine()}\n{compiler}\n"
        f"{' '.join(FLAGS)}\nCPU affinity {affinity}\n"
        "One thread, std::chrono::steady_clock, nanoseconds\n"
    )
    (directory / "timings.csv").write_text("".join(result))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=("profile", "time", "all"))
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--out", type=Path, default=ROOT / "replay")
    args = parser.parse_args()
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        exe = str(Path(tmp) / "experiment")
        subprocess.run([CXX, *FLAGS, str(ROOT / "experiment.cpp"), "-o", exe], check=True)
        if args.mode != "time":
            profile(exe, out, args.jobs)
        if args.mode != "profile":
            timings(exe, out)


if __name__ == "__main__":
    main()
