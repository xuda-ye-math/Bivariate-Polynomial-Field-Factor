---
namespace: 5_absolute/5_orbits
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/3_fields.md
  - ../3_ordinary/5_factorization.md
  - 3_small.md
  - 4_large.md
---

# Recovering an orbit over the work field

Let $H$ be as in [test](3_small.md#5_absolute/3_small::def::test) and use [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time). A direct cubic algorithm will suffice to make the expected bound uniform in all degrees.

---

<a id="5_absolute/5_orbits::lem::direct"></a>`lem::direct` << [5_absolute/3_small::def::test](3_small.md#5_absolute/3_small::def::test), [1_arithmetic/1_model::def::ordinary](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary)

**Lemma (Direct test).**
For any divisor $t$ of $n$, an exact answer, including the factor on success, can be obtained in expected $\widetilde O(n^3)$ bits.

**Proof.**
Draw an irreducible polynomial of degree $t$ over $L$ and prepare a single prime field power basis of $L_t$ by the sampling and basis construction of [closed](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::closed), at expected cost $\widetilde O(t^3)$. The inclusion of $L$ in the new basis can be recorded on its polylogarithmically many basis elements. Thus all input coefficients can be embedded in $\widetilde O(tn^2)$ bits.

Apply [main](../3_ordinary/5_factorization.md#3_ordinary/5_factorization::thm::main) over $L_t$. Its element length is $\widetilde O(t)$, so the cost is $\widetilde O(tn^2+t^2n)$. By [orbit](../1_arithmetic/1_model.md#1_arithmetic/1_model::lem::orbit) the answer is positive exactly when there are $t$ factors. Return one of them in the relative basis by converting its $O((n/t)^2)$ coefficients, each in $\widetilde O(t^2)$ bits by the inverse coordinate matrix. All bounds fit since $t\le n$. $\blacksquare$

---

<a id="5_absolute/5_orbits::prop::orbit"></a>`prop::orbit` << [5_absolute/3_small::def::test](3_small.md#5_absolute/3_small::def::test), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Proposition (Orbit and representative).**
One can recover $r$ and a normalized absolutely irreducible factor of $H$ over a power basis of $L_r/L$ in expected $\widetilde O(n^2)$ bits.

**Proof.**
For a given $t$ use independent attempts. With probability $1/(n+1)$ apply [direct](#5_absolute/5_orbits::lem::direct). Otherwise use [small](3_small.md#5_absolute/3_small::prop::small), [middle](4_large.md#5_absolute/4_large::prop::middle) or [large](4_large.md#5_absolute/4_large::prop::large) in the appropriate range, repeating on a restart.

The cubic cost has weight $1/(n+1)$, so each attempt takes expected $\widetilde O(n^2)$ bits. The probability of completion is bounded below independently of $n$, by the three range estimates for sufficiently large $n$ and the direct test for all remaining degrees. Only exact answers are returned.

Find the prime factorization of the small integer $n$ by trial division. Test all prime powers dividing it. There are at most $\log_2 n$ such powers. The highest successful power of each prime, or one if none succeeds, gives its exact contribution to $r$, since $r\mid n$. Multiply these contributions. If $r=1$, return the normalized $H$, with $Z$ as the defining polynomial of the trivial extension.

Otherwise test $t=r$ once more. The returned $u$ satisfies $r\mid u\mid r$, so this gives an irreducible factor of degree $n/r$ over $L_r$. By [orbit](../1_arithmetic/1_model.md#1_arithmetic/1_model::lem::orbit) it is absolutely irreducible. Normalize in the original coordinates. The extra logarithmic factor is absorbed by the time convention. $\blacksquare$
