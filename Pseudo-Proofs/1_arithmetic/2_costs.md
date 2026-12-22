---
namespace: 1_arithmetic/2_costs
imports:
  - 1_model.md
---

# Arithmetic costs

We use the bit convention in [time](1_model.md#1_arithmetic/1_model::def::time). Table lengths and extension degrees are polynomial in the original input length. The displayed bit costs in this file are for a small work field. For arbitrary $q$ multiply each such cost by $\log q$. Field operation counts are unchanged.

<a id="1_arithmetic/2_costs::lem::arithmetic"></a>`lem::arithmetic` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Dense arithmetic).**
Over a work field or a degree $e$ extension in a power basis, the following operations on tables of length $v$ cost $\widetilde O(ev)$ bits. Take $e=1$ over the work field.

* Univariate multiplication, monic division, extended gcd, and series inversion at a unit.
* Products, remainders and Chinese remaindering for monic polynomials of total degree at most $v$, with coprime moduli for reconstruction. The total length includes the input dividend.
* Evaluation and interpolation at distinct points, translation and scaling, and multiplication on a bivariate rectangle with $v$ entries.

The bounds also hold for a fixed number of field layers if $e$ is the total degree. Multiplication, monic division and inversion of series with known inverse constant term work over monic quotient rings of the same lengths.

**Proof.**
Pack a convolution over the prime field as an integer product. Leave space in each digit for a product of two residues times the number of summands. For a table of length $v$ over a degree $e$ extension, with $w=[L:\mathbb F_p]$, the digit length is $O(\log p+\log(evw+2))$. The packed integers thus have $\widetilde O(ev\log q)$ bits.

Apply [Integers](../references.md#references::ref::Integers) and reduce the resulting digits. For a fixed number of polynomial axes, use mixed radices exceeding each sum of input degrees. The product of the padded lengths is at most a constant times the rectangle size for equal bounds on both inputs. This includes the axes of a fixed tower of monic quotients. Before dividing by a monic modulus on any axis, reduce its coefficients in all lower layers. Keep these coefficients reduced during every operation of the division.

Inverse series double their precision by $V\mapsto V(2-AV)$, since the error squares. Reversing a monic divisor gives a series with constant term one. This proves the division bounds, including the reductions in a tower by induction on its fixed height. Prime field reduction and inversion use fast integer division and extended gcd as in [Inversion](../references.md#references::ref::Inversion).

Extension field inverses use polynomial extended gcd. The fast Euclidean algorithm<sup>[Euclid](../references.md#references::ref::Euclid)</sup> uses a quasi-linear number of coefficient operations. In a tower the same argument applies recursively, since its height is bounded.

A balanced product tree has $O(\log(v+2))$ levels and total degree $O(v)$ on each. Remainders descend this tree. Given two residues modulo coprime $A,B$, add to the first residue a multiple of $A$ determined using $A^{-1}\bmod B$. This gives reconstruction and the linear-modulus cases give evaluation and interpolation.

To translate a polynomial, split it at its middle coefficient, translate the two halves and combine with a power of the translated variable. Each level costs only a quasi-linear number of operations. No factorial is divided out. $\blacksquare$

---

<a id="1_arithmetic/2_costs::lem::matrices"></a>`lem::matrices` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Uniform matrix products).**
An $m$ by $m$ matrix product over a degree $e$ extension of a work field costs $\widetilde O(e m^\omega)$ bits, uniformly in the prime and extension. Polynomial entries of length $v$ introduce a factor $\widetilde O(v)$.

**Proof.**
By [OpenAI](../references.md#references::ref::OpenAI) the $j$-th root of the rank over $\mathbb Q$ at side $2^j$ tends to $2^{9/4}$, since the tensor at side $2^j$ is the $j$-th tensor power of the tensor at side two. Only the upper bound is needed. See also [Amanov](../references.md#references::ref::Amanov). Fix $b=2^j$ admitting a rational bilinear formula with $R<b^\omega$ products. Enumerate finite descriptions by length, verifying each coefficient of the product tensor and comparing integer powers for the rank bound. The search has finite cost depending only on $\omega$.

Multiply each of the two input maps and the output map by a common positive denominator $D$. Lift prime field entries to $[0,p)$ and pad the matrices with zeros to the least power $b^k\ge m$. The integer block formula gives $D^3$ times a matrix product. If all recursive calls return $D^{3(k-1)}$ times their products, the output is $D^{3k}$ times the required product. Divide by this integer exactly before reduction modulo $p$, including when $p\mid D$.

For entries of bit length $u$, a fixed linear map adds at most a constant to the maximum length, and a leaf product at most doubles it. Thus every intermediate has $O(u+k)$ bits. Including the leaves, the number of integer operations is bounded by

$$
     O\bigg(\sum_{i=0}^k R^i b^{2(k-i)}\bigg)=O(m^\omega),
     \qquad \max\{2,\log_b R\}<\omega.
$$

For polynomial and extension entries first pack every entry as in [arithmetic](#1_arithmetic/2_costs::lem::arithmetic), reserving $\lceil\log m\rceil$ extra bits per digit for the sum of $m$ products. The exact unscaled integer output can then be unpacked without carries between digits. Reduce prime field digits and the field axes after unpacking. The packed length is $\widetilde O(ev\log q)$, which gives the stated bit cost including division, unpacking and reductions.

For a count of field operations alone, apply the same asymptotic rank bound over the field in question. The unscaled field formula gives the same recurrence. Alternatively reduce the rational identity at every prime not dividing $D$ and search over the finitely many remaining prime fields for their own identities. This gives a uniform field operation bound. $\blacksquare$

---

<a id="1_arithmetic/2_costs::lem::approximants"></a>`lem::approximants` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Shifted approximants).**
Let $A$ have $m$ rows over a polynomial ring in $Z$ over a field, with column $j$ reduced modulo $Z^{a_j}$, where $a_j>0$ and $\sigma=\sum_j a_j\ge m$. For integer shifts $s_i$ of polynomial magnitude one can compute a shifted Popov basis of all rows $u$ satisfying

$$
                  (uA)_j=0\bmod Z^{a_j}
$$

in $\widetilde O(m^{\omega-1}\sigma)$ field operations. Over a degree $e$ extension the bit cost is $\widetilde O(e m^{\omega-1}\sigma)$. If the basis rows have shifted degrees $\delta_i$, a combination with polynomial multipliers $c_i$ has shifted degree $\max_i(\deg c_i+\delta_i)$. The shifted degree of $u$ means $\max_i(\deg u_i+s_i)$, with $\deg 0=-\infty$.

**Proof.**
Apply [Popov](../references.md#references::ref::Popov) with the matrix multiplication cost of [matrices](#1_arithmetic/2_costs::lem::matrices). The bound follows by summing the polynomial matrix costs at the successive halved lengths, with fast polynomial arithmetic as in [arithmetic](#1_arithmetic/2_costs::lem::arithmetic).

Equivalently one can take a slightly smaller fixed admissible multiplication exponent first and absorb logarithmic factors in the gap. Only polynomial lengths and shifts occur. The bit cost also accounts for the coefficient arrays, permutations and degree comparisons. The shifted leading vectors of the basis rows are independent. The coefficients attaining the greatest shifted degree in a combination therefore cannot cancel. $\blacksquare$

---

<a id="1_arithmetic/2_costs::cor::kernel"></a>`cor::kernel` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Corollary (Ordinary linear equations).**
A matrix with $m$ columns and $O(m)$ rows can be reduced to a basis of its kernel in $\widetilde O(m^\omega)$ field operations. A nonsingular square matrix can be inverted in the same bound.

**Proof.**
Apply [approximants](#1_arithmetic/2_costs::lem::approximants) to the transpose with all orders one and zero shift, appending zero columns if needed. The constant rows of the basis span precisely the constant solutions by the shifted degree formula.

For inversion of $A$ one may apply this construction to the left kernel of the vertical stack of $A$ and $-I$, ordering the two blocks so that the pivots are in the last block. For the rightmost pivot convention, each constant solution has the form $(v,vA)$. The last block can be arbitrary, so all constant pivots must be in this block. Their columns in Popov form are unit vectors on the constant rows. Thus the first block, after matching the pivot order, is $A^{-1}$. $\blacksquare$
