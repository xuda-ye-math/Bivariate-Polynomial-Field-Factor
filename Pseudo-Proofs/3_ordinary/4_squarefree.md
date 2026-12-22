---
namespace: 3_ordinary/4_squarefree
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/4_lifting.md
  - ../2_geometry/1_shear.md
  - 1_closed_points.md
  - 2_moments.md
  - 3_kernel.md
---

# Squarefree factorization

We work in $L=\mathbb F_q$ with a single power basis over the prime field. Degree parameters in each lemma are local.

---

<a id="3_ordinary/4_squarefree::lem::combine"></a>`lem::combine` << [3_ordinary/2_moments::def::labels](2_moments.md#3_ordinary/2_moments::def::labels), [1_arithmetic/4_lifting::def::fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Certified recombination).**
For a factored regular fiber as in [labels](2_moments.md#3_ordinary/2_moments::def::labels), with $q>(d+2)^{100}$, all monic irreducible factors of $S$ over $L$ can be recovered in expected bit time

$$
                 \widetilde O\big((d^2+ed+s^\omega)\log q\big).
$$

**Proof.**
Lift by [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift). Find the kernel of [kernel](3_kernel.md#3_ordinary/3_kernel::prop::kernel). Put two local indices in the same class exactly when their coordinates agree on every basis vector. With the basis vectors written as rows this requires sorting the columns. The true space contains the indicator of each true group, so the classes refine the true grouping, even on a failed random choice.

For each class multiply its local lifts modulo $C$ and take the coefficient representatives of $T$ degree below $m_C$. Check that the total degree of every product equals its $Y$ degree. On failure resample the tests. On success the full product has total degree $d<m_C$ and agrees with $S$ modulo $C$. It therefore equals $S$.

The same argument within each true group shows that its class products multiply to the corresponding irreducible factor. Each class product has positive degree, so there was just one class in the group. Conversely, when the kernel is exact, uniqueness of lifting gives the true factors and all checks pass.

At each depth of the product trees the sum of the $Y$ degrees is at most $d$. By [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic) the lift, products and checks together cost $\widetilde O((d^2+m_Cd)\log q)$ bits. The expected number of kernel computations is bounded by $4/3$. Since $m_C<16d+2e$, the kernel and sorting costs are covered. $\blacksquare$

---

<a id="3_ordinary/4_squarefree::lem::line"></a>`lem::line` << [1_arithmetic/4_lifting::def::fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (A regular line).**
Let $S$ be squarefree of degree $n\ge1$, with $q>(3n+2)^{1000}$. In expected $\widetilde O(n^2\log q)$ bits one can choose affine coordinates making its $Y$ degree $n$ and its specialization at $T=0$ squarefree of degree $n$.

**Proof.**
Choose the $Y$ direction as in [direction](../2_geometry/1_shear.md#2_geometry/1_shear::lem::direction) with the variables interchanged, complete to a basis and translate $T$ by an independent uniform scalar. A nonzero vector retaining degree and giving a nonzero directional derivative on each geometric factor fails to be obtained with probability at most $2n/q$ by the leading form and at most $n$ linear conditions.

For such a direction the resultant with $S_Y$ is nonzero of degree at most $n^2$ by [contact](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::contact). The translation adds failure probability at most $n^2/q$. Check only the resulting degree and the gcd on the line. Apply [coordinates](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::coordinates) and [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic), repeating as needed. $\blacksquare$

---

<a id="3_ordinary/4_squarefree::prop::squarefree"></a>`prop::squarefree` << [3_ordinary/1_closed_points::def::trial](1_closed_points.md#3_ordinary/1_closed_points::def::trial), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time), [1_arithmetic/1_model::def::ordinary](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary)

**Proposition (Squarefree inputs).**
For $S$ as in [line](#3_ordinary/4_squarefree::lem::line), its ordinary factorization over $L$ takes expected bit time

$$
                      \widetilde O\big(n^2\log q+n(\log q)^2\big).
$$

**Proof.**
In each independent attempt make the following random choice.

* With probability $n/(n+1)$ use [reduction](1_closed_points.md#3_ordinary/1_closed_points::prop::reduction). On rejection begin a fresh attempt. If there is a residual polynomial apply [combine](#3_ordinary/4_squarefree::lem::combine) to its given fiber.
* With probability $1/(n+1)$ take a regular line by [line](#3_ordinary/4_squarefree::lem::line), make the polynomial monic and factor the fiber by [fiber](1_closed_points.md#3_ordinary/1_closed_points::lem::fiber). Apply [combine](#3_ordinary/4_squarefree::lem::combine) with $e=1$ to the whole polynomial.

In both cases invert the coordinate changes and normalize in the original order, keeping the original leading coefficient. Polynomial automorphisms preserve irreducibility. For the cubic shear the sum of degrees before inversion is $3n$. The sum of their squares is at most $9n^2$, so the inverse substitutions use $\widetilde O(n^2\log q)$ bits.

In the first case $e\le2\lceil n^{1/6}\rceil$, the residual degree is at most $3n$ and $s\le n^{6/7}$. Since $\omega<7/3$, we have $s^\omega\le n^2$. In the second case $s\le n$ and the additional $n^\omega\log q$ term is weighted by $1/(n+1)$. Thus each attempt has the claimed expected cost.

The probability of success is bounded below uniformly. It tends to one for large $n$ by the reduction estimate, and the second case gives a positive uniform bound for the finitely many remaining degrees. The event of reaching the $j$-th attempt depends only on the first $j-1$ attempts. Its probability is the $(j-1)$-st power of the failure probability. Summing this geometric series multiplies the mean cost of one attempt by the reciprocal success probability. This allows the cost of an attempt to depend on its own outcome and needs no effective threshold on $n$. $\blacksquare$
