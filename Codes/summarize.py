#!/usr/bin/env python3
"""Check the rank trajectories and timing controls, then rebuild the summary CSVs."""

import argparse
import csv
import gzip
import math
import statistics
from collections import Counter, defaultdict
from itertools import zip_longest
from pathlib import Path

from run import ROOT, TIMED, design, first, rows

TESTS = ("powers", "both")


def check(ok, msg):
    if not ok:
        raise ValueError(msg)


def write(path, data):
    with path.open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(data[0]), lineterminator="\n")
        w.writeheader()
        w.writerows(data)


def interval(x, n):
    """Pointwise Wilson interval, under independent Bernoulli sampling."""
    z = 1.959963984540054
    a = x + z**2 / 2
    b = z * math.sqrt(x * (1 - x / n) + z**2 / 4)
    return round((a - b) / (n + z**2), 8), round((a + b) / (n + z**2), 8)


def expected():
    for panel, p, r, s, stop, count, seed in design():
        for i in range(count):
            yield panel, p, r, s, stop, seed, i


def summarize(path):
    hits = defaultdict(Counter)
    pairs = defaultdict(Counter)
    earliest = defaultdict(list)
    timed = {}
    exceptions = []
    degrees = {}
    with gzip.open(path / "ranks.csv.gz", "rt", newline="") as f:
        for row, key in zip_longest(csv.DictReader(f), expected()):
            check(row is not None and key is not None, "incomplete or unexpected input")
            panel, p, r, s, stop, seed, i = key
            prefix = tuple(int(row[k]) for k in ("p", "r", "s", "m_max", "seed", "draw"))
            check((row["panel"], *prefix) == key, "wrong batch or draw")
            d, h, order = (int(row[k]) for k in ("d", "h", "order"))
            check(stop >= order >= 1 and d >= s * h and h >= stop - 2, "degree or fiber")
            check(degrees.setdefault((p, r), d) == d, "fiber degree")
            group = panel, p, r, s
            counter = hits[group]
            counter["n"] += 1
            at_rule = []
            profiles = [[0, 0, 0] + list(map(int, row[test].split())) for test in TESTS]
            for b, method in enumerate(TESTS):
                ranks = profiles[b]
                check(len(ranks) == stop + 1, "profile length")
                for m in range(3, stop + 1):
                    inc = m - 2 if b and (m - 1) % p else m - 2 - (m - 2) // p
                    check(ranks[m - 1] <= ranks[m] <= min(r - s, ranks[m - 1] + inc), "rank")
                    if b:
                        check(ranks[m] >= profiles[0][m], "power sum rows lost")
                    counter[b, m] += int(ranks[m] == r - s)
                # stop+1 is a censoring code, never printed as an observed precision.
                hit = next((m for m in range(3, stop + 1) if ranks[m] == r - s), stop + 1)
                if panel == "sizes":
                    earliest[r, b].append(hit)
                if panel != "fields":
                    m = first(p, r - 1, b) + 1
                    check(m <= stop, "operational rule outside sample")
                    at_rule.append(int(hit <= m))
                    if panel == "sizes" and r in TIMED and seed % 100 == 0 and i < 31:
                        timed[r, i, b] = d, m, at_rule[-1]
                    if panel == "blocks" and not at_rule[-1]:
                        exceptions.append(
                            {
                                "s": s,
                                "seed": seed,
                                "draw": i,
                                "test": method,
                                "m": m,
                                "ord_truncated": order,
                                "first_hit": hit if hit <= stop else "",
                            }
                        )
            if panel == "blocks":
                pairs[s][tuple(at_rule)] += 1

    critical, fields, sizes = [], [], []
    for (panel, p, r, s), counter in sorted(hits.items()):
        n = counter["n"]
        item = {"r": r, "d": degrees[p, r], "n": n}
        for b, method in enumerate(TESTS):
            m = first(p, r - s, b)
            if panel == "sizes":
                values = earliest[r, b]
                check(len(values) == n, "precision count")
                stop = first(2, r - 1, False) + 2
                check(sum(x > stop for x in values) < n / 2, "median censored")
                item[method + "_min"] = m
                item[method + "_median"] = statistics.median(values)
                item[method + "_censored"] = sum(x > stop for x in values)
                item[method + "_at_min"] = counter[b, m]
                item[method + "_next"] = counter[b, m + 1]
                continue
            if panel == "fields" and rows(p, 12, b) != r - 1:
                continue
            N = rows(p, m, b)
            surplus = N - (r - s)
            if panel == "fields":
                check(m == 12 and surplus == 0, "square test")
            model = math.prod(1 - p ** (-j) for j in range(surplus + 1, N + 1))
            x = counter[b, m]
            lo, hi = interval(x, n)
            record = {
                "p": p,
                "r": r,
                "d": degrees[p, r],
                "s": s,
                "test": method,
                "m": m,
                "rows": N,
                "delta": surplus,
                "n": n,
                "uniform": round(model, 12),
                "hits": x,
                "next_hits": counter[b, m + 1],
                "lower95": lo,
                "upper95": hi,
            }
            (critical if panel == "blocks" else fields).append(record)
        if panel == "sizes":
            sizes.append(item)
    critical.sort(key=lambda a: (a["delta"], a["s"]))
    fields.sort(key=lambda a: (a["p"], TESTS.index(a["test"])))
    check(len(critical) == 8 and len(fields) == 10, "missing comparisons")
    write(path / "blocks.csv", critical)
    write(path / "fields.csv", fields)
    write(path / "sizes.csv", sizes)
    write(path / "exceptions.csv", exceptions)
    rule = []
    for s, z in sorted(pairs.items()):
        c = hits["blocks", 2, 91, s]
        rule.append(
            {
                "s": s,
                "n": sum(z.values()),
                "powers20": c[0, 20],
                "both17": c[1, 17],
                "powers21": c[0, 21],
                "both18": c[1, 18],
                "both_pass": z[1, 1],
                "power_only": z[1, 0],
                "derivatives_only": z[0, 1],
                "both_fail": z[0, 0],
            }
        )
    write(path / "rule.csv", rule)
    print("Verified", sum(z["n"] for z in hits.values()), "draws on", len(hits), "panels")
    return timed


def timings(path, expected_timed):
    measured = defaultdict(dict)
    with (path / "timings.csv").open() as f:
        for row in csv.DictReader(f):
            r, d, i, j, position, b, m, ok, ns = map(int, row.values())
            check(expected_timed[r, i, b] == (d, m, ok), "timed and untimed grouping")
            a = measured[r, i, b]
            check(j not in a and 0 <= j < 5 and ns > 0, "bad timing")
            check(position in (0, 1) and (i + j + position) % 2 == b, "order")
            a[j] = ns
    check(measured.keys() == expected_timed.keys(), "missing timing data")
    record = []
    for r in TIMED:
        for b, method in enumerate(TESTS):
            values = [measured[r, i, b] for i in range(31)]
            check(all(len(t) == 5 for t in values), "incomplete repeats")
            vals = sorted(statistics.median(t.values()) for t in values)
            d, m, _ = expected_timed[r, 0, b]
            record.append(
                {
                    "r": r,
                    "d": d,
                    "test": method,
                    "m": m,
                    "n": 31,
                    "repeats": 5,
                    "first_quartile_ns": vals[7],
                    "median_ns": vals[15],
                    "third_quartile_ns": vals[23],
                }
            )
    write(path / "time.csv", record)
    print("Verified", len(measured) * 5, "timings")


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("folder", type=Path, nargs="?", default=ROOT / "results")
    ap.add_argument("--without-times", action="store_true")
    opts = ap.parse_args()
    reference = summarize(opts.folder)
    if not opts.without_times:
        timings(opts.folder, reference)
