---
namespace: 4_geometric/4_kernel
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - 1_labels.md
  - 2_projection.md
  - 3_rank.md
---

# The kernel of the shifted equations

Use the normal basis coordinates in the trace tables<sup>[tables](2_projection.md#4_geometric/2_projection::def::tables)</sup>. We count bit operations as in [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time), over a small work field, with local degree $d$ polynomially bounded in the input degree plus two and $9/4<\omega<7/3$.

---

<a id="4_geometric/4_kernel::lem::shifts"></a>`lem::shifts` << [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time), [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels)

**Lemma (All shifts of a system of rows).**
Let $R$ have $O(s)$ rows defining $L$-linear forms on $W$, in normal bases ordered by successive $q$-th powers. The space

$$
\{v\in W: RF^j v=0\ \text{for }0\le j<t\}
$$

admits a representation from which its dimension and a uniform random element can be obtained in total expected bit time $\widetilde O(ts^\omega)$, including construction. The sample is uniform for every fixed $R$.

**Proof.**

1. **Cyclic shifts as multiplication.**
   Use an indeterminate $X$. Let $v_{ib}$ be the coordinates in position $i$ with $0\le b<t$, and encode them by $z_i(X)=\sum_{b<t}v_{ib}X^b$. Each application of $F$ multiplies $z_i$ by $X$ modulo $X^t-1$. For a row with coefficients $u_{ib}$ write

   $$
   u_i(X)=\sum_{b<t}u_{ib}X^{-b}\pmod{X^t-1},\qquad \deg u_i<t .
   $$

   The constant coefficient of $\sum_i u_i(X)X^j z_i(X)$ modulo $X^t-1$ is precisely that row evaluated on $F^jv$. As $j$ varies, all coefficients of $\sum_i u_i z_i$ occur in this way. Thus the complete system is $Nz\equiv0\bmod X^t-1$ for the polynomial matrix $N$ with rows $(u_i)_i$. This argument works also when $X^t-1$ has repeated roots.

2. **A bounded degree kernel.**
   Pad with zero rows if needed so that $N$ has $l\ge s$ rows, still $l=O(s)$. Use a column $a'$ of $l$ additional polynomials of degrees less than $t$. Then

   $$
   Nz-(X^t-1)a'\equiv0\pmod{X^{2t}}
   $$

   is an exact polynomial identity since all terms have degree less than $2t$. Each admissible $z$ has a unique $a'$ since multiplication by $X^t-1$ is injective in the polynomial ring. Its degree bound follows by division of $Nz$ by $X^t-1$.

   Apply [approximants](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::approximants) to the transpose of the block matrix $[\,N\ \ -(X^t-1)I_l\,]$ with zero shifts and all orders $2t$. There are $s+l$ rows and the sum of the orders is $2tl\ge s+l$. The bit cost is

   $$
   \widetilde O\bigl((s+l)^{\omega-1}\,2tl\bigr)
      =\widetilde O(ts^\omega).
   $$

3. **Uniform sampling.**
   Let the resulting basis rows have degrees $\delta_i$. Their degrees are at most $2t$. Indeed, the approximant module contains $X^{2t}$ times every unit row. By the predictable degree formula, their expansions use only basis rows of degree at most $2t$, and these must span the full rank over $L(X)$.

   The same formula allows an independent polynomial multiplier of degree less than $t-\delta_i$ for each row, with multiplier zero whenever this bound is nonpositive. The solution space therefore has dimension

   $$
   \sum_i\max(0,t-\delta_i).
   $$

   Choose all allowed multiplier coefficients independently and uniformly in $L$. The basis gives a unique representation, and projection onto $z$ is bijective on the bounded solutions. Thus the projected sample is uniform. Only rows with $\delta_i<t$ enter the combination. By [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic), the multiplications and additions take $\widetilde O(ts^2)$ bits, within the claimed bound. $\blacksquare$

---

<a id="4_geometric/4_kernel::lem::assembly"></a>`lem::assembly` << [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time), [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/2_projection::def::tables](2_projection.md#4_geometric/2_projection::def::tables), [4_geometric/2_projection::def::projection](2_projection.md#4_geometric/2_projection::def::projection), [4_geometric/2_projection::def::evaluation](2_projection.md#4_geometric/2_projection::def::evaluation)

**Lemma (Construction of the rows).**
With the local lifts and normal basis fixed, the matrices $\Pi_Q$ and $A_1F-A^{[q]}$ require three trace tables. All other operations to construct their $L$-coordinate rows cost $\widetilde O(m_Cd+ts^2)$ expected bits.

**Proof.**

1. **Parameters and values on the simple fibers.**
   A quartic extension $H/L$ can be obtained by sampling monic quartics. There are $(q^4-q^2)/4$ irreducible ones by counting elements of degree four in Frobenius orbits. A quartic is irreducible precisely when it divides $X^{q^4}-X$ and is coprime to $X^{q^2}-X$. This gives an expected polylogarithmic construction by repeated squaring and gcd. Sampling uniform field coordinates by rejection from binary intervals has constant expected overhead.

   Draw $Q$ as in [projection](2_projection.md#4_geometric/2_projection::def::projection) and the points as in [evaluation](2_projection.md#4_geometric/2_projection::def::evaluation). Test distinctness before multipoint evaluation. Evaluating each $Y$ coefficient of $S$ at the $m$ points costs $\widetilde O(d(d+m))$ bits in total by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic). Checking squarefreeness costs $\widetilde O(md)$ bits by gcd. The checks succeed with probability at least one half by [minor](3_rank.md#4_geometric/3_rank::lem::minor).

   Compute $b_j^q$ in $H[Y]/S(z_j,Y)$ by repeated squaring in $\widetilde O(d)$ bits per point. For either reduced representative $b_j$ or $b_j^q$, the coefficients of its quotient by $S(z_j,Y)$ at exponents $-1,\ldots,-d$ give the full functional on $1,Y,\ldots,Y^{d-1}$ by [rank](3_rank.md#4_geometric/3_rank::lem::rank). Series inversion gives them within the same bound. Reduction changes only the polynomial part of each fraction after multiplication by $Y^i$.

2. **The three inputs.**
   Compute $Z$ and all $Z'(z_j)$. Interpolating the $d$ columns of the identities

   $$
   [Y^{d-1-i}]\,I_\xi(z_j,Y)=Z'(z_j)\xi_j(Y^i)
      \qquad(0\le i<d)
   $$

   costs $\widetilde O(md)$ bits for both families. Multiplication by $C$ and monic division by $Z$ in the $T$ variable give $Q_\mu,Q_\nu$ within $\widetilde O(m_Cd)$ bits. Their $T$-degrees are less than $m_C$.

   Form the three inputs $Q^\ast,Q_\mu^\ast,Q_\nu^\ast$ by the transformation of [columns](2_projection.md#4_geometric/2_projection::lem::columns). This uses three bivariate products on rectangles of size $O(m_Cd)$, truncation in $Y$, and reduction modulo $C$. The first table gives $\Pi_Q$ in its first $s$ rows. The other two give the Vandermonde moments of $A,A_1$.

3. **Inverting the moments.**
   For one column with moments $u_k=\sum_j z_j^k w_j$, compute

   $$
   V(T)=\biggl[Z(T)\sum_{k=0}^{m-1}u_k T^{-1-k}\biggr]_{\deg_T\ge0}.
   $$

   The series is the beginning of $\sum_j w_j/(T-z_j)$. The omitted terms have only negative powers after multiplication by $Z$. Hence $V(z_j)=Z'(z_j)w_j$. Multiplication and evaluation cost $\widetilde O(m)$ bits per column. There are $st$ columns in each of the two matrices. Entrywise $q$-th powers, the permutation of columns by $F$, and expansion into four $L$-coordinates all fit in $\widetilde O(ts^2)$ bits. $\blacksquare$

---

<a id="4_geometric/4_kernel::prop::kernel"></a>`prop::kernel` << [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time), [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/2_projection::def::tables](2_projection.md#4_geometric/2_projection::def::tables)

**Proposition (Kernel for geometric labels).**
Given the lifted local factors $J_i$ and a normal basis of $L_t/L$ in $E$, one can construct $O(s)$ random $L$-linear forms on $W$ and impose their simultaneous cyclic shifts by all powers of $F$. The common kernel $V$ satisfies

$$
U\subseteq V,\qquad F(V)=V,\qquad
\Pr(V\ne U)=O(d^4/q^3).
$$

In particular the failure probability is $O(d^6/q^2)$. The expected bit cost is $\widetilde O(m_Cd+ts^\omega)$ plus three trace tables<sup>[tables](2_projection.md#4_geometric/2_projection::def::tables)</sup>, each with $6s$ rows and $st$ columns. This includes computing $\dim_L V$ and sampling one uniform element of $V$ in normal basis coordinates, conditional on the constructed forms.

**Proof.**

1. **Construction and containment.**
   Take the two systems from [assembly](#4_geometric/4_kernel::lem::assembly), expanding each $H$ entry into four $L$-coordinates. This gives $4(s+6s)=28s$ rows. They annihilate $U$ by [preservation](2_projection.md#4_geometric/2_projection::lem::preservation). The shifts preserve $U$ by [dimension](1_labels.md#4_geometric/1_labels::lem::dimension). Since $F^t=1$, imposing all shifts yields an $F$-invariant kernel.

2. **Equality with high probability.**
   After scalar extension to $\Omega$, a vector satisfying the expanded rows also satisfies the original equations over $H$ viewed in $\Omega$. Indeed each original row is the linear combination of its coordinate rows with the corresponding basis elements of $H/L$. If $V$ strictly contains $U$, then $V_\Omega/U_\Omega$ is a nonzero $F$-invariant subspace. Over the algebraically closed field it contains an eigenvector. This contradicts simultaneous injectivity on the eigenspaces in [rank](3_rank.md#4_geometric/3_rank::lem::rank) except on the stated exceptional event.

3. **Cost.**
   Apply [shifts](#4_geometric/4_kernel::lem::shifts) to the expanded rows. Its expected bit cost and the cost in [assembly](#4_geometric/4_kernel::lem::assembly) sum to $\widetilde O(m_Cd+ts^\omega)$ outside the three tables, since $\omega>2$. The shifted system is solved exactly for every choice of the rows. $\blacksquare$
