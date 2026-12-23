// Truncated logarithmic derivatives and linear grouping.
#pragma once
#include "lift.hpp"
#include <map>

namespace experiment {
using Matrix = std::vector<Poly>;

// Store the row (t,k) at t*m+k. One entry per local irreducible.
inline Matrix rows(const std::vector<Series> &local, bool both, bool audit = false) {
    int m = int(local[0].size()), r = int(local.size());
    Matrix out(m * m);
    for (int t = 2; t < m; ++t)
        for (int k = 1; k < t; ++k)
            if (k % p || (both && t % p))
                out[t * m + k].resize(r);
    for (int i = 0; i < r; ++i) {
        int n = degree(local[i][0]);
        Matrix b(m, Poly(m)), power(m, Poly(m)), extra;
        if (both)
            extra = power;
        for (int k = 1; k <= m - 2; ++k) {
            // Coefficient of Z^k in the reversed monic lift B.
            if (k <= n)
                for (int t = 0; t < m; ++t) {
                    const auto &f = local[i][t];
                    if (degree(f) >= n - k)
                        b[k][t] = f[n - k];
                }
            // Divide -Z B_Z and -T B_T by B, whose Z-constant term is 1.
            for (int j = 1; j < k && j <= n; ++j) {
                for (int u = 0; u < m; ++u) {
                    int a = b[j][u];
                    if (!a)
                        continue;
                    for (int t = u; t < m; ++t)
                        power[k][t] += a * power[k - j][t - u];
                    if (both)
                        for (int t = u; t < m; ++t)
                            extra[k][t] += a * extra[k - j][t - u];
                }
            }
            for (int t = 0; t < m; ++t) {
                power[k][t] = mod(-k * b[k][t] - power[k][t]);
                if (both)
                    extra[k][t] = mod(-t * b[k][t] - extra[k][t]);
                if (audit && both)
                    check(!mod(t * power[k][t] - k * extra[k][t]), "mixed derivatives");
                if (!out[t * m + k].empty())
                    out[t * m + k][i] = k % p ? power[k][t] : extra[k][t];
            }
        }
    }
    return out;
}

// Incremental elimination. Equal columns of a right kernel basis form groups.
class Kernel {
    int r;
    Matrix pivot;

  public:
    int rank = 0;
    explicit Kernel(int r) : r(r), pivot(r) {}
    void add(Poly a) {
        for (int i = 0; i < r; ++i)
            if (a[i]) {
                if (pivot[i].empty()) {
                    int c = inverse(a[i]);
                    for (int j = i; j < r; ++j)
                        a[j] = a[j] * c % p;
                    pivot[i] = std::move(a);
                    ++rank;
                    return;
                }
                int c = a[i];
                for (int j = i; j < r; ++j)
                    a[j] = mod(a[j] - c * pivot[i][j]);
            }
    }
    Poly groups() const {
        Matrix columns(r);
        for (int f = 0; f < r; ++f)
            if (pivot[f].empty()) {
                Poly x(r);
                x[f] = 1;
                for (int i = r - 1; i >= 0; --i)
                    if (!pivot[i].empty()) {
                        int v = 0;
                        for (int j = i + 1; j < r; ++j)
                            v += pivot[i][j] * x[j];
                        x[i] = mod(-v);
                    }
                for (int j = 0; j < r; ++j)
                    columns[j].push_back(x[j]);
            }
        std::map<Poly, int> classes;
        Poly result(r);
        for (int i = 0; i < r; ++i)
            result[i] = classes.emplace(columns[i], int(classes.size())).first->second;
        return result;
    }
};

// The timed test takes only the input, the first fiber tree and the precision.
inline Poly group(const Series &f, const Tree &tree, int m, bool both) {
    auto local = tree.lift(Series(f.begin(), f.begin() + m));
    auto a = rows(local, both);
    Kernel kernel(int(local.size()));
    for (auto &row : a)
        if (!row.empty())
            kernel.add(std::move(row));
    return kernel.groups();
}

inline int capacity(int m, bool both) {
    int count = 0;
    for (int t = 2; t < m; ++t)
        for (int k = 1; k < t; ++k)
            count += bool(k % p || (both && t % p));
    return count;
}
inline int precision(int r, bool both) {
    int m = 2;
    while (capacity(m, both) < r - 1)
        ++m;
    return m + 1;
}
} // namespace experiment
