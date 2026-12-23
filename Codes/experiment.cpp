// One deterministic batch. run.py supplies the parameters and CSV headers.
#include "tests.hpp"
#include <chrono>
#include <iostream>
#include <string>

using namespace experiment;

static bool recovered(const Poly &groups, int s) {
    for (int i = 0; i < int(groups.size()); ++i)
        if (groups[i] != i % s)
            return false;
    return true;
}

// The assignment is used here only for checks, never to construct rows or pivots.
static void profile(const Tree &tree, const Series &f, int r, int s, bool audit) {
    int m = int(f.size());
    auto local = tree.lift(f, audit);
    auto a = rows(local, true, audit);
    Kernel powers(r), both(r);
    int order = 0;
    while (order < m && (f[order].empty() || !f[order][0]))
        ++order;
    std::cout << ',' << order;
    for (int t = 2; t < m; ++t) {
        for (int k = 1; k < t; ++k) {
            auto &v = a[t * m + k];
            if (v.empty())
                continue;
            for (int b = 0; b < s; ++b) {
                int sum = 0;
                for (int i = b; i < r; i += s)
                    sum += v[i];
                check(sum % p == 0, "block indicator");
            }
            if (k % p)
                powers.add(v);
            both.add(std::move(v));
        }
        check(powers.rank <= both.rank && both.rank <= r - s, "rank bounds");
        for (auto *test : {&powers, &both}) {
            if (audit || test->rank == r - s || t == m - 1) {
                auto groups = test->groups();
                check(recovered(groups, s) == (test->rank == r - s), "partition and rank");
                Poly owner(r, -1);
                for (int i = 0; i < r; ++i) {
                    int &b = owner[groups[i]];
                    if (b < 0)
                        b = i % s;
                    check(b == i % s, "cross-block merge");
                }
            }
        }
        std::cout << ',' << powers.rank << ',' << both.rank;
    }
    std::cout << '\n';
}

static void times(const Tree &tree, const Series &f, int r, int s, int i) {
    using Clock = std::chrono::steady_clock;
    const int m[2] = {precision(r, false), precision(r, true)};
    check(std::max(m[0], m[1]) <= int(f.size()), "timing precision");
    Poly expected[2];
    for (int b = 0; b < 2; ++b)
        expected[b] = group(f, tree, m[b], b);
    for (int repeat = 0; repeat < 5; ++repeat) {
        for (int j = 0; j < 2; ++j) {
            int b = (i + repeat + j) % 2;
            auto start = Clock::now();
            auto result = group(f, tree, m[b], b);
            auto elapsed =
                std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - start);
            check(result == expected[b], "timing replay");
            std::cout << r << ',' << degree(f[0]) << ',' << i << ',' << repeat << ',' << j << ','
                      << b << ',' << m[b] << ',' << recovered(result, s) << ',' << elapsed.count()
                      << '\n';
        }
    }
}

int main(int argc, char **argv) try {
    check(argc == 8, "usage: experiment profile|time p r s m count seed");
    std::string mode = argv[1];
    check(mode == "profile" || mode == "time", "mode");
    p = std::stoi(argv[2]);
    check(p == 2 || p == 3 || p == 5 || p == 17 || p == 101, "prime");
    int r = std::stoi(argv[3]), s = std::stoi(argv[4]), m = std::stoi(argv[5]),
        n = std::stoi(argv[6]);
    check(1 <= s && s < r && r <= 256 && 3 <= m && m <= 40 && n > 0, "size limits");
    Random rng(std::stoull(argv[7]));
    auto base = fiber(r);
    int d = 0, h = 2600;
    for (const auto &a : base)
        d += degree(a);
    check(d <= 2600, "degree limit");
    Factors blocks(s, Poly{1});
    for (int i = 0; i < r; ++i)
        blocks[i % s] = product(blocks[i % s], base[i]);
    for (const auto &b : blocks)
        h = std::min(h, degree(b));
    check(h >= m - 2, "block degree");
    Tree tree(base);
    for (int i = 0; i < n; ++i) {
        auto f = draw(blocks, m, rng);
        if (mode == "time")
            times(tree, f, r, s, i);
        else {
            std::cout << i << ',' << d << ',' << h;
            profile(tree, f, r, s, i == 0);
        }
    }
} catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
}
