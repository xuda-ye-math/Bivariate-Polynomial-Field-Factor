---
namespace: 6_multivariate/4_norms
imports:
  - ../1_arithmetic/2_costs.md
  - 1_tables.md
  - 2_planes.md
---

# Computing a norm at closed points

For the norm of one polynomial we can use the conjugates of an evaluation point. Knowing a value over a degree $e$ point gives a residue modulo its degree $e$ minimal polynomial. We also compute the coefficient of a first order perturbation of the norm.

---

<a id="6_multivariate/4_norms::def::small"></a>`def::small` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [6_multivariate/2_planes::def::section](2_planes.md#6_multivariate/2_planes::def::section)

**Definition (Field length for absolute factors).**
For this calculation assume

$$
M\le \log_2^{O(1)}\bigl(B_r(d)+2\bigr).
$$

Take $L=\mathbb F_q$ as in [section](2_planes.md#6_multivariate/2_planes::def::section) with $[L:K]$ polylogarithmic in $B_r(d)+2$. All soft bounds use [dense](1_tables.md#6_multivariate/1_tables::def::dense) for the original input, even for a factor of degree $h\ll d$. In a degree $e$ extension $E/L$ in a power basis, a field operation or a $q$-th power costs $\widetilde O(e)$ bits by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic) and binary powering.

---

<a id="6_multivariate/4_norms::lem::norm"></a>`lem::norm` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [def::small](#6_multivariate/4_norms::def::small)

**Lemma (Norm and its first variation).**
Suppose $h=ea\le d$ with $e,a\ge1$. Given two polynomials $G,V$ of total degree at most $a$ in $r$ variables over $E$, write $\gamma$ for the $q$-power map on their coefficients. The two coefficient tables of

$$
\prod_{i=0}^{e-1}\bigl(\gamma^iG+\epsilon\,\gamma^iV\bigr)
    \pmod{\epsilon^2}
$$

over $L$ can be computed in Las Vegas expected bit time $\widetilde O(B_r(h))$. Only the original two tables are needed as input.

**Proof.**

1. **Two free variables.**
   Each output polynomial has total degree at most $h$ and is fixed by $\gamma$ because the factors are permuted cyclically. Keep two variables $X,Y$ free. In the remaining $r-2$ variables use the degree $h$ grid of [grid](1_tables.md#6_multivariate/1_tables::lem::grid) with nodes in $L$. For each of the $O(a^2)$ coefficient polynomials of $G,V$ in $X,Y$, pad the other variables to the common degree bound $h$ and evaluate on this grid. The cost is

   $$
   \widetilde O\bigl(e a^2 B_{r-2}(h)\bigr).
   $$

   Evaluation commutes with coefficient Frobenius since the grid nodes are in $L$. After recovering the products for all bivariate slices, interpolate each of the $O(h^2)$ output coefficients in $X,Y$ on the same grid. This costs $\widetilde O(h^2 B_{r-2}(h))$ bits. By [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes), it remains to spend at most $\widetilde O(h^2)$ bits on each bivariate product.

2. **Points of degree $e$.**
   Write $E=L[\beta]$ and let $P$ be the monic minimal polynomial of $\beta$. Choose $a+1$ independent uniform $c_j\in L$ and put

   $$
   \beta_j=\beta+c_j,\qquad P_j(X)=P(X-c_j).
   $$

   Require the product of the $P_j$ to be squarefree. Each $P_j$ is irreducible of degree $e$. A collision of two polynomials forces $c_j-c_k=\gamma^i\beta-\beta$ for some $i<e$, so the rejection probability is at most $\binom{a+1}{2}e/q<1/2$. Translations, the product tree and the gcd with the derivative cost $\widetilde O(e(a+1))=\widetilde O(h)$ bits per trial. These points work for all slices.

3. **Values of a bivariate product.**
   For a fixed slice, generate its $e$ conjugates by successive coefficient powers. The cost for both inputs is $\widetilde O(e^2a^2)$ bits. For each of their $O(ea)$ columns in $Y$, evaluate the polynomial in $X$ at all $\beta_j$ over $E$. By [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic) this again costs $\widetilde O(e^2a^2)$ bits in total. The point $\beta_j$ is held fixed while the coefficients run over the conjugates.

   At each point multiply the $e$ polynomials in $Y$ with the indicated perturbations. Their degree bounds sum to $h$. A balanced tree takes $\widetilde O(eh)$ bits per point, since multiplication modulo $\epsilon^2$ uses only three ordinary products and an addition. The $a+1$ points cost $\widetilde O(h^2)$ bits together.

4. **Reconstruction.**
   Take either output and one coefficient in $Y$. Its unknown polynomial in $X$ belongs to $L[X]$ and has degree at most $h$. Write its value at $\beta_j$ as $V_j(\beta)$ with $\deg V_j<e$ in the supplied power basis. Its residue modulo $P_j$ is then $V_j(X-c_j)$. The total modulus degree is $e(a+1)>h$, so these residues recover the coefficient uniquely. All translations and the Chinese remainder step take $\widetilde O(h)$ bits per coefficient, or $\widetilde O(h^2)$ per slice. This is exact for every accepted set of points. $\blacksquare$
