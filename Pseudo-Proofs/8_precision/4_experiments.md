---
namespace: 8_precision/4_experiments
imports:
  - 1_tests.md
  - 2_relations.md
  - 3_probability.md
---

# Numerical checks on regular fibers

These observations use the two matrices in [rows](1_tests.md#8_precision/1_tests::def::rows). The measurements concern recovery of the prescribed partition. The proofs of the probability estimates do not depend on the measurements.

---

<a id="8_precision/4_experiments::def::protocol"></a>`def::protocol` << [8_precision/1_tests::def::blocks](1_tests.md#8_precision/1_tests::def::blocks), [8_precision/1_tests::def::rows](1_tests.md#8_precision/1_tests::def::rows), [8_precision/2_relations::as::sampling](2_relations.md#8_precision/2_relations::as::sampling)

**Definition (Experimental protocol).**
Use a prime field and the first $r$ monic irreducibles ordered by degree, then by the integer with the coefficients as base $p$ digits, constant coefficient first. Assign them cyclically to $s$ blocks. Use fixed seeds of MT19937-64 and rejection sampling to simulate [sampling](2_relations.md#8_precision/2_relations::as::sampling) through the maximum precision. Coefficients above it do not affect the recorded ranks by uniqueness of lifting.

Multiply the blocks and lift their product starting from the individual irreducibles. The algorithm has no access to the prescribed assignment. At each precision check that every row sums to zero on each block. Then [grouping](1_tests.md#8_precision/1_tests::lem::grouping) identifies recovery with rank $r-s$. At full target rank also compare the actual groups with the assignment.

Use the same coefficient draws for all precisions and both tests on a given fiber and partition. Denote by $m_*$ the least precision at which $N\ge r-s$ for the test in question. For the numerical comparison use the finite product in [critical](3_probability.md#8_precision/3_probability::thm::critical).

---

<a id="8_precision/4_experiments::rem::sizes"></a>`rem::sizes` << [def::protocol](#8_precision/4_experiments::def::protocol)

**Observation (First recovery).**
Use $\mathbb F_2$ and one block. For $8\le r\le256$ with $r\equiv0,1\bmod 8$, take 256 draws per size. Stop two orders past $m_*$ for the power sums. Retain any unobserved first recovery as larger than the last precision. At most three such observations occur per test and size, so the two middle order statistics are known in every sample.

The median first recovery equals $m_*$ at 57 of the 63 sizes for power sums and at 59 sizes for both derivatives. In all remaining cases it equals $m_*+1$.

---

<a id="8_precision/4_experiments::rem::fields"></a>`rem::fields` << [def::protocol](#8_precision/4_experiments::def::protocol)

**Observation (Square systems).**
Take one block, $m=12$ and $r=N+1$ separately for each test. The counts below use 8192 draws per distinct fiber, with 65536 draws in all. The tests use identical rows on the same inputs at $p=17,101$. The uniform column gives the reference percentage rounded to two decimals for both sizes in each row.

| $p$ | $r$ for powers | $r$ for both | Uniform (%) | Power hits | Both hits |
|---:|---:|---:|---:|---:|---:|
| 2 | 31 | 46 | 28.88 | 2352 | 2352 |
| 3 | 41 | 53 | 56.01 | 4601 | 4581 |
| 5 | 49 | 55 | 76.03 | 6226 | 6264 |
| 17 | 56 | 56 | 93.77 | 7647 | 7647 |
| 101 | 56 | 56 | 99.00 | 8104 | 8104 |

---

<a id="8_precision/4_experiments::rem::blocks"></a>`rem::blocks` << [def::protocol](#8_precision/4_experiments::def::protocol)

**Observation (Surplus rows).**
Over $\mathbb F_2$ take $r=91$ and $d=652$. For each block count use 8192 fresh draws through precision 22. The surplus $\Delta$ is measured at $m_*$. The last two columns count recoveries.

| Test | $s$ | $m_*$ | $\Delta$ | Uniform (%) | At $m_*$ | At $m_*+1$ |
|---|---:|---:|---:|---:|---:|---:|
| Powers | 1 | 20 | 0 | 28.88 | 2367 | 8184 |
| Both | 7 | 16 | 0 | 28.88 | 2423 | 8155 |
| Powers | 2 | 20 | 1 | 57.76 | 4722 | 8188 |
| Both | 1 | 17 | 2 | 77.01 | 6283 | 8191 |
| Both | 2 | 17 | 3 | 88.01 | 7191 | 8192 |
| Powers | 4 | 20 | 3 | 88.01 | 7164 | 8191 |
| Both | 4 | 17 | 5 | 96.91 | 7935 | 8192 |
| Powers | 7 | 20 | 6 | 98.45 | 8080 | 8192 |

The rule in [precision](3_probability.md#8_precision/3_probability::cor::precision) does not use $s$. With the four block counts equally represented it gives 32755 recoveries at $m=21$ for power sums and 32767 at $m=18$ for both derivatives, out of 32768. At the preceding precisions the counts are 22333 and 29564. For both derivatives with $s=7$, the table stops at $m=17$. All 8192 draws recovered at $m=18$.

For the unique failure of the second rule, $s=1$ and $f(T,0)\equiv T^{21}\pmod{T^{22}}$. Thus $Y$ itself lifts the simple fiber factor $Y$ modulo $T^{21}$, so its reversed lift is one and its column is zero. Both tests reach rank 90 at precision 22.

---

<a id="8_precision/4_experiments::rem::times"></a>`rem::times` << [def::protocol](#8_precision/4_experiments::def::protocol)

**Observation (Time for grouping).**
On one core of an AMD Ryzen 9 9950X3D, time the lifting from the prepared fiber tree, construction of the chosen matrix, elimination and grouping. Use the first 31 draws per indicated size of the one-block experiment. Apply [precision](3_probability.md#8_precision/3_probability::cor::precision) separately to both tests. After warming up each test take the median of five runs per input, alternating the order, then the median over inputs. Each timing covers one grouping attempt, including misses. It excludes input generation, fiber preparation, retries, reconstruction and certification. These are measurements of the elementary implementation, which uses ordinary products and elimination.

| $r$ | $d$ | Power precision | Both precision | Powers (ms) | Both (ms) |
|---:|---:|---:|---:|---:|---:|
| 16 | 64 | 10 | 9 | 0.072 | 0.066 |
| 32 | 169 | 14 | 12 | 0.472 | 0.399 |
| 64 | 416 | 18 | 15 | 2.232 | 1.788 |
| 128 | 986 | 25 | 21 | 11.459 | 9.114 |
| 256 | 2296 | 34 | 29 | 63.229 | 50.829 |
