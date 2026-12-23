// Independent check, using only the C++ standard library. Evaluate the draw
// on each of the four affine lines by arithmetic over F_2 modulo T^22.
#include <bit>
#include <cstdint>
#include <cstdio>
#include <random>
#include <stdexcept>
using Word = std::uint32_t;
static constexpr Word mask = (Word(1) << 22) - 1;
static Word mul(Word a, Word b) {
    Word p = 0;
    while (b) {
        if (b & 1)
            p ^= a;
        b >>= 1;
        a <<= 1;
    }
    return p & mask;
}
static int deg(Word a) { return 31 - std::countl_zero(a); }
static bool irreducible(Word a) {
    for (Word b = 2; 2 * deg(b) <= deg(a); ++b) {
        Word v = a;
        while (deg(v) >= deg(b))
            v ^= b << (deg(v) - deg(b));
        if (v == 0)
            return false;
    }
    return true;
}
int main() {
    Word lines[4] = {1, 1, 1, 1};
    int n = 0, d = 0;
    for (Word g = 2; n < 91; ++g)
        if (irreducible(g)) {
            d += deg(g);
            ++n;
            for (Word a = 0; a < 4; ++a) {
                Word val = 0;
                for (int j = deg(g); j >= 0; --j)
                    val = mul(val, a) ^ ((g >> j) & 1);
                lines[a] = mul(lines[a], val);
            }
        }
    if (d != 652)
        throw std::logic_error("fiber");
    std::mt19937_64 rng(280353897);
    Word p[4] = {1, 1, 1, 1};
    for (int i = 0; i <= 90; ++i)
        for (int y = 0; y < d; ++y) {
            Word v = 0;
            for (int t = 1; t <= d - y && t < 22; ++t)
                v ^= Word(rng() & 1) << t;
            if (i == 90)
                for (Word a = 0; a < 4; ++a) {
                    lines[a] ^= mul(v, p[a]);
                    p[a] = mul(p[a], a);
                }
        }
    std::puts("constant,slope,valuation,coefficient_bits");
    for (Word a = 0; a < 4; ++a)
        std::printf("%u,%u,%d,%u\n", a & 1, a >> 1, std::countr_zero(lines[a]), lines[a]);
}
