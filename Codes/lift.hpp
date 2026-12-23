// Polynomial arithmetic for the prime fields and size bounds of Appendix C.
// Coefficients in Y are stored in increasing order. The empty vector is zero.
#pragma once
#include <algorithm>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace experiment {
using Poly = std::vector<int>;
using Series = std::vector<Poly>; // coefficients in T
using Factors = std::vector<Poly>;
using Random = std::mt19937_64;
inline int p; // one prime field per process

inline void check(bool ok, const char *why) {
    if (!ok)
        throw std::runtime_error(why);
}
inline int degree(const Poly &a) { return int(a.size()) - 1; }
inline int mod(int x) {
    int r = x % p;
    return r < 0 ? r + p : r;
}
inline int inverse(int a) {
    for (int x = 1; x < p; ++x)
        if (a * x % p == 1)
            return x;
    throw std::runtime_error("non-unit");
}
inline void trim(Poly &a) {
    while (!a.empty() && a.back() == 0)
        a.pop_back();
}
inline void reduce(Poly &a) {
    for (int &v : a)
        v = mod(v);
    trim(a);
}
// Accumulate before reduction. The limits m <= 40, d <= 2600 and p <= 101
// give at most 40 * 2601 * 100^2 per coefficient in a series product.
inline void add_product(Poly &c, const Poly &a, const Poly &b) {
    if (a.empty() || b.empty())
        return;
    auto size = a.size() + b.size() - 1;
    if (c.size() < size)
        c.resize(size);
    for (std::size_t i = 0; i < a.size(); ++i) {
        int x = a[i];
        if (!x)
            continue;
        for (std::size_t j = 0; j < b.size(); ++j)
            c[i + j] += x * b[j];
    }
}
inline Poly product(const Poly &a, const Poly &b) {
    Poly c;
    add_product(c, a, b);
    reduce(c);
    return c;
}
inline Poly difference(Poly a, const Poly &b) {
    if (a.size() < b.size())
        a.resize(b.size());
    for (std::size_t i = 0; i < b.size(); ++i)
        a[i] = mod(a[i] - b[i]);
    trim(a);
    return a;
}
inline std::pair<Poly, Poly> divide(Poly a, const Poly &b) {
    check(!b.empty(), "zero divisor");
    Poly q(std::max(0, degree(a) - degree(b) + 1));
    int inv = inverse(b.back());
    for (int i = degree(q); i >= 0; --i) {
        int x = q[i] = mod(mod(a[i + degree(b)]) * inv);
        if (x)
            for (int j = 0; j <= degree(b); ++j)
                a[i + j] -= x * b[j];
    }
    reduce(a);
    return {std::move(q), std::move(a)};
}
inline Poly reciprocal(const Poly &b, const Poly &a) {
    Poly x = a, y = divide(b, a).second, u, v = {1};
    while (!y.empty()) {
        auto [q, r] = divide(x, y);
        auto w = difference(u, product(q, v));
        x = std::move(y);
        y = std::move(r);
        u = std::move(v);
        v = std::move(w);
    }
    check(degree(x) == 0, "fiber not squarefree");
    return product(u, Poly{inverse(x[0])});
}

// Trial division is sufficient for these small irreducibles. Enumerate by
// degree and then by the base-p integer with constant coefficient first.
inline Factors fiber(int r) {
    Factors factors;
    for (int d = 1; int(factors.size()) < r; ++d) {
        Poly f(d + 1);
        f[d] = 1;
        do {
            bool irreducible = true;
            for (const auto &g : factors) {
                if (2 * degree(g) > d)
                    break;
                if (divide(f, g).second.empty()) {
                    irreducible = false;
                    break;
                }
            }
            if (irreducible)
                factors.push_back(f);
            if (int(factors.size()) == r)
                break;
            int j = 0;
            while (j < d && ++f[j] == p)
                f[j++] = 0;
            if (j == d)
                break;
        } while (true);
    }
    return factors;
}
inline Series multiply(const Series &a, const Series &b) {
    Series c(a.size());
    for (int i = 0; i < int(a.size()); ++i) {
        for (int j = 0; j <= i; ++j)
            add_product(c[i], a[j], b[i - j]);
        reduce(c[i]);
    }
    return c;
}
inline int sample(Random &rng) {
    // Discard a prefix so the length of the remaining interval is divisible by p.
    auto prime = std::uint64_t(p);
    std::uint64_t x;
    do {
        x = rng();
    } while (x < (-prime) % prime);
    return int(x % prime);
}
inline Series draw(const Factors &blocks, int m, Random &rng) {
    Series f;
    for (const auto &g : blocks) {
        int h = degree(g);
        Series b(m);
        b[0] = g;
        for (int t = 1; t < m && t <= h; t++)
            b[t].resize(h - t + 1);
        for (int i = 0; i < h; ++i)
            for (int t = 1; t < m && t <= h - i; t++)
                b[t][i] = sample(rng);
        for (auto &a : b)
            trim(a);
        f = f.empty() ? std::move(b) : multiply(f, b);
    }
    return f;
}

// A balanced product tree on the irreducible factors of the first fiber.
// No assignment of factors to blocks is available to the lifting algorithm.
class Tree {
    struct Node {
        Poly base, inv;
        int left = -1, right = -1;
    };
    std::vector<Node> tree;
    int build(const Factors &f, int i, int j) {
        if (j - i == 1)
            tree.push_back({f[i], {}});
        else {
            int k = (i + j) / 2;
            int l = build(f, i, k), r = build(f, k, j);
            const auto &a = tree[l].base;
            const auto &b = tree[r].base;
            tree.push_back({product(a, b), reciprocal(b, a), l, r});
        }
        return int(tree.size()) - 1;
    }
    void split(int pos, Series f, std::vector<Series> &leaves, bool audit) const {
        const auto &node = tree[pos];
        if (node.left < 0) {
            leaves.push_back(std::move(f));
            return;
        }
        Series a(f.size()), b(f.size());
        a[0] = tree[node.left].base;
        b[0] = tree[node.right].base;
        for (int t = 1; t < int(f.size()); ++t) {
            // At this order solve b[0]*a[t] + a[0]*b[t] = e.
            Poly known;
            for (int i = 1; i < t; ++i)
                add_product(known, a[i], b[t - i]);
            auto e = difference(f[t], known);
            a[t] = divide(product(e, node.inv), a[0]).second;
            auto [v, rem] = divide(difference(e, product(b[0], a[t])), a[0]);
            check(rem.empty() && degree(v) < degree(b[0]), "Hensel correction");
            b[t] = std::move(v);
        }
        if (audit)
            check(multiply(a, b) == f, "recomposition");
        split(node.left, std::move(a), leaves, audit);
        split(node.right, std::move(b), leaves, audit);
    }

  public:
    explicit Tree(const Factors &base) { build(base, 0, int(base.size())); }
    std::vector<Series> lift(Series f, bool audit = false) const {
        check(f[0] == tree.back().base, "specialization");
        std::vector<Series> leaves;
        split(int(tree.size()) - 1, std::move(f), leaves, audit);
        return leaves;
    }
};
} // namespace experiment
