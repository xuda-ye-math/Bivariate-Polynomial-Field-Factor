---
namespace: 1_arithmetic/5_expansion
imports:
  - 1_model.md
  - 2_costs.md
  - 3_fields.md
---

# Expansion at a closed point

Let $P\in L[T]$ be monic irreducible of degree $e$ and put $\alpha=T\bmod P$. We assume $L$ small and work with a single power basis for $L$ over its prime field. This includes $L=\mathbb F_p$.

<a id="1_arithmetic/5_expansion::lem::expansion"></a>`lem::expansion` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Taylor coefficients in a residue field).**
For $f\in L[T]$ of length $v$ and $a\ge1$, the first $a$ coefficients of $f(\alpha+x)$ can be computed in $\widetilde O(v+ea)$ bits, uniformly in the characteristic.

**Proof.**
Reduce $f$ modulo $P^a$ over $L$. This preserves the required coefficients, since $P(\alpha+x)$ has zero constant term. Use integer lifts of the defining polynomial of $L$, of $P$ and of the reduced input. Keep both moduli monic. Compute in the resulting successive quotients over $\mathbb Z/p^b\mathbb Z$ with

$$
                    b=1+\lceil\log_2(a+1)\rceil^2 .
$$

The residue class of $T$ in the second quotient is now a lift of $\alpha$ at which the lifted $P$ vanishes exactly. We can reduce any intermediate polynomial modulo a power of this same $P$ before taking a local expansion of the corresponding length. Each ring is free on its monomial basis over $\mathbb Z/p^b\mathbb Z$.

Write $D_i f=[x^i]\,f(T+x)$. At a node of length $l>1$, put $j=\lfloor l/2\rfloor$. Compute the expansions of

$$
                 f\bmod P^j,\qquad (D_j f)\bmod P^{l-j}
$$

to lengths $j$ and $l-j$ recursively. Length one is just reduction modulo $P$. The first expansion supplies the lower part. Coefficient $i$ of the second expansion equals

$$
             \binom{j+i}{j}D_{j+i}f(\alpha),\qquad 0\le i<l-j.
$$

This follows by expanding $f(T+x+y)$ in the two variables. The $p$-valuation of the binomial coefficient is at most $\lfloor\log_p l\rfloor$ by the factorial valuation formula. Divide each integer coordinate first by this power of $p$, retaining the correspondingly smaller precision, then by the remaining unit. The total loss along a path is at most $\lceil\log_2 a\rceil^2$. Thus reduction modulo $p$ at the root gives the required coefficients.

All forward computations use the full precision $b$. For evaluating a Hasse derivative of a polynomial of degree below $el$, tabulate the $p$-valuations and the unit parts of the factorials through $el$ by successive multiplication. Ratios of the unit parts and differences of the valuations give the required binomials.

The tables, powers and monic divisions use $\widetilde O(el)$ bits by [arithmetic](2_costs.md#1_arithmetic/2_costs::lem::arithmetic), since even the lifted integers have polylogarithmic bit length. The lengths on each level sum to $a$. Adding the first reduction proves the bound. $\blacksquare$

---

<a id="1_arithmetic/5_expansion::cor::specialization"></a>`cor::specialization` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Corollary (Specialization in an absolute power basis).**
Use a degree $e$ closed point given by [absolute_point](3_fields.md#1_arithmetic/3_fields::lem::absolute_point). For a polynomial $S\in L[T,Y]$ of total degree $d\ge1$, computing $S(\alpha+x,Y)\bmod x^a$ in the absolute power basis costs $\widetilde O(d(d+ea))$ bits.

**Proof.**
Split each $Y$ coefficient into prime-field polynomials using the basis of $L$. Apply [expansion](#1_arithmetic/5_expansion::lem::expansion) over $\mathbb F_p$ to each with the defining polynomial of $\alpha$ of degree $e[L:\mathbb F_p]$. Combine the truncated outputs using the images of the basis elements of $L$. There are only polylogarithmically many coordinates in $L$. Each of the $d+1$ coefficients costs $\widetilde O(d+ea)$ bits, including recombination. $\blacksquare$
