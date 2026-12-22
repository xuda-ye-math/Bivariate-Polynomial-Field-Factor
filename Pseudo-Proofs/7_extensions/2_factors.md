---
namespace: 7_extensions/2_factors
imports:
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/3_fields.md
  - ../1_arithmetic/4_lifting.md
  - ../3_ordinary/4_squarefree.md
  - ../5_absolute/6_fields.md
  - ../6_multivariate/1_tables.md
  - ../6_multivariate/2_planes.md
  - ../6_multivariate/4_norms.md
  - ../6_multivariate/5_absolute.md
  - 1_subfields.md
---

# All splitting types at once

Use [catalog](1_subfields.md#7_extensions/1_subfields::def::catalog) and the field and size conventions there. The number $e$ refers to the absolute orbit of the fixed ordinary factor $H$ of degree $n$. All fields for this factor use one ambient copy of $K_e$.

---

<a id="7_extensions/2_factors::lem::labels"></a>`lem::labels` << [7_extensions/1_subfields::def::catalog](1_subfields.md#7_extensions/1_subfields::def::catalog), [6_multivariate/1_tables::def::dense](../6_multivariate/1_tables.md#6_multivariate/1_tables::def::dense)

**Lemma (One common line).**
In expected $\widetilde O(B_r(n))$ bits one can choose line coordinates in a work field $L$ as in [bases](1_subfields.md#7_extensions/1_subfields::lem::bases) with the following properties. The degree of $H$ on the line is $n$ and the restriction is squarefree. Write $S$ for this restriction made monic and $G_j$ for the monic restriction of $\gamma^jG$. For every prime power $c>1$ dividing $e$ one obtains $v_c\in L[Y]$ of degree less than $n$ satisfying

$$
                 v_c\equiv \gamma^j\theta_c\pmod{G_j},
                      \qquad 0\le j<e,
$$

where $\theta_c$ is the generator selected in [bases](1_subfields.md#7_extensions/1_subfields::lem::bases).

**Proof.**
Take $L$ by [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling) with degree prime to $n$, retaining the inclusion and inverse on $K$. Choose a regular line and transverse coordinates $T$ by [good](../6_multivariate/2_planes.md#6_multivariate/2_planes::lem::good) and [coordinates](../6_multivariate/1_tables.md#6_multivariate/1_tables::lem::coordinates), checking just the degree and squarefreeness on the line.

In two variables one may simply use [line](../3_ordinary/4_squarefree.md#3_ordinary/4_squarefree::lem::line). The estimates for constructing the work field and the line still apply since both base and work field lengths are polylogarithmic in the original table length. Use $T=0$ for the line.

The defining polynomial of $K_e$ stays irreducible over $L$. In this single power basis generate all $e$ conjugates of the original representative and restrict them to the same line, then make them monic. Only coefficients over $K_e$ are conjugated, keeping the line fixed. This costs $\widetilde O(e^2 B_r(n/e))$ bits, at most $\widetilde O(B_r(n))$ by [sizes](../6_multivariate/1_tables.md#6_multivariate/1_tables::lem::sizes).

The $G_j$ are coprime and multiply to $S$. For each $c$ construct $v_c$ by Chinese remaindering over $L K_e$ by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic), including the conjugate values in $\widetilde O(en)$ bits. There are at most $\log_2 e$ such $c$. Frobenius over $L$ increases the index on both sides by $[L:K]$ modulo $e$, so uniqueness gives $v_c\in L[Y]$. $\blacksquare$

---

<a id="7_extensions/2_factors::lem::step"></a>`lem::step` << [7_extensions/1_subfields::def::catalog](1_subfields.md#7_extensions/1_subfields::def::catalog), [6_multivariate/1_tables::def::dense](../6_multivariate/1_tables.md#6_multivariate/1_tables::def::dense)

**Lemma (Passing from one divisor to the next).**
Let $g=ac\mid e$, where $c>1$ is a power of a prime and $\gcd(a,c)=1$. Suppose we have $H_a$ in the line coordinates of [labels](#7_extensions/2_factors::lem::labels), monic in $Y$, its monic restriction $S_a$, the inverse of $S_a'$ modulo $S_a$, and all the residues $v_b\bmod S_a$ for the listed prime powers $b$. The corresponding data for $g$ and the normalized $H_g$ in original coordinates can be obtained in

$$
       \widetilde O\bigg(g^2+\frac{2^{w(g)}}a B_r(n)+
                           a B_r(n/a)\bigg)
$$

bits. For $a=1$ the initial data come from $H$ and the common line.

**Proof.**
Use the bases of [bases](1_subfields.md#7_extensions/1_subfields::lem::bases), adjoining the axis for $c$ to the $a$ coordinates. Compute over $L K_g$

$$
                  S_g=\gcd\big(S_a,(v_c\bmod S_a)-\theta_c\big)
$$

with monic normalization. On a root of $G_j$, the two conditions are $a\mid j$ and $c\mid j$, since $\theta_c$ has degree $c$ over $K$. They amount to $g\mid j$. Thus $S_g$ is the required line factor of degree $n/g$. Reduce each saved residue further modulo $S_g$. By [gcd](1_subfields.md#7_extensions/1_subfields::lem::gcd) and [arithmetic](1_subfields.md#7_extensions/1_subfields::lem::arithmetic) this costs $\widetilde O(g^2+2^{w(g)}gn/a)$ bits, including all the prime powers.

Let $C=S_a/S_g$ and $U_a=1/S_a'\bmod S_a$. Differentiating $S_a=S_g C$ gives

$$
        C^{-1}\bmod S_g=S_g'U_a\bmod S_g,\qquad
        U_g=C U_a\bmod S_g .
$$

The initial derivative inverse for $S$ is computed over $L$ by extended gcd. At all later steps these formulas require only monic divisions, additions and products.

Read the previous table at cost $\widetilde O(a B_r(n/a))$ bits. Before extending coefficients, discard terms of transverse degree above $n/g$. In the new field lift just the pair $S_g,C$ for the monic transform of $H_a$, keeping transverse degrees through $n/g$.

By [lifting](../6_multivariate/1_tables.md#6_multivariate/1_tables::lem::lifting) the result on the first side is the entire monic transform of $H_g$, since that factor has degree $n/g$ and the prescribed line seed. The lift starts with the inverse just computed.

The series operations in [series](../6_multivariate/1_tables.md#6_multivariate/1_tables::lem::series) work with the product bound of [arithmetic](1_subfields.md#7_extensions/1_subfields::lem::arithmetic). The grid nodes, interpolation denominators and affine parameters may be chosen in $L$. Univariate transforms on the grids can be done separately on every $L$ coordinate. This bounds the cost of the lift by

$$
      \widetilde O\big(2^{w(g)}g(n/a)B_{r-1}(n/g)\big).
$$

Indeed the corrections use monic division and multiplication, and all transverse truncations use the indicated precision. These operations also cover $r=2$ by single variable truncation. Since $r-1\ge1$,

$$
 \frac{B_{r-1}(n/g)}{B_{r-1}(n)}
       \le\frac{n/g+1}{n+1}\le\frac2g,\qquad
 nB_{r-1}(n)\le B_r(n)\log_2 B_r(n)
$$

by the binomial product and [sizes](../6_multivariate/1_tables.md#6_multivariate/1_tables::lem::sizes). The lift and the earlier univariate work therefore fit the claim.

Retain the line coordinates for future steps. Undo the coordinate change on a copy by [coordinates](../6_multivariate/1_tables.md#6_multivariate/1_tables::lem::coordinates), using the [affine changes](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::coordinates) in two variables.

Normalize its leading coefficient by one inversion and scale. This costs $\widetilde O(g^2+2^{w(g)}g B_r(n/g))$ bits, included by the same size estimates. The result belongs to $K_g$ by its defining product. Its tensor coordinates therefore lie in $K$ and can be read by the inverse inclusion. $\blacksquare$

---

<a id="7_extensions/2_factors::cor::extensions"></a>`cor::extensions` << [7_extensions/1_subfields::def::catalog](1_subfields.md#7_extensions/1_subfields::def::catalog), [6_multivariate/1_tables::def::dense](../6_multivariate/1_tables.md#6_multivariate/1_tables::def::dense), [6_multivariate/4_norms::def::small](../6_multivariate/4_norms.md#6_multivariate/4_norms::def::small)

**Corollary (All finite extensions).**
For $r\ge2$ and $M\le\log^{O(1)}(\binom{d+r}{r}+2)$, all the tables in [catalog](1_subfields.md#7_extensions/1_subfields::def::catalog) for the input, together with multiplicities, can be prepared in expected bit time

$$
                      \widetilde O\bigg(\binom{d+r}{r}\bigg).
$$

Given a positive integer $k$ in binary, one can select the tables for the degree $k$ extension in $\widetilde O(d+\log(k+2))$ bits. Expanding all the selected conjugates in the specified subfields costs a further $\widetilde O(\binom{d+r}{r})$ bits.

**Proof.**
Start with [absolute](../5_absolute/6_fields.md#5_absolute/6_fields::thm::absolute) for $r=2$ or [absolute](../6_multivariate/5_absolute.md#6_multivariate/5_absolute::cor::absolute) for $r\ge3$. For each $H$ make the preparations in [bases](1_subfields.md#7_extensions/1_subfields::lem::bases) and [labels](#7_extensions/2_factors::lem::labels).

Order divisors of $e$ increasingly. For each $g>1$ remove the full power $c$ of any one of its prime divisors and apply [step](#7_extensions/2_factors::lem::step) from $a=g/c$. An $a$ is used at most $\log_2 e$ times. By [sizes](../6_multivariate/1_tables.md#6_multivariate/1_tables::lem::sizes),

$$
     \sum_{a\mid e}a B_r(n/a)
          \le6B_r(n)\sum_{a\mid e}1/a,\qquad
     \sum_{g\mid e}g^2\le e^2\sum_{i\ge1}1/i^2 .
$$

For the other cost write $\tau(a)$ for the number of divisors of $a$. Then $2^{w(g)}=2\cdot2^{w(a)}\le 2\tau(a)$ and

$$
   \sum_{\substack{g\mid e\\g>1}}\frac{2^{w(g)}}{a}
       \le 2\log_2 e\sum_{a\mid e}\frac{\tau(a)}a
       \le 2\log_2 e\bigg(\sum_{i=1}^e\frac1i\bigg)^2.
$$

The last inequality counts factorizations of $a$ into two positive integers. Hence all work for $H$ fits $\widetilde O(B_r(n))$. Sum over the factors by [sizes](../6_multivariate/1_tables.md#6_multivariate/1_tables::lem::sizes).

For the query, take $g=\gcd(k,e)$ for each $H$. The orbits of addition by $k$ modulo $e$ are the residue classes modulo $g$. Thus $\gamma^jH_g$ for $0\le j<g$ are precisely its irreducible factors over $K_k$, all of degree $n/g$ and with the original multiplicity. Build a product tree of the orbit lengths. Their product has at most $d+1$ bits. Read $k$ sequentially from the high end, in blocks of at most $d$ bits. Append each block to the running residue and reduce modulo the root product, then pass the final residue down the tree.

Thus no operation needs precision depending on the full length of $k$ and the cost per block is $\widetilde O(d)$ bits. Coprimality is unnecessary. Their sum is at most $d$, so fast integer multiplication and division by [Integers](../references.md#references::ref::Integers) and [Inversion](../references.md#references::ref::Inversion) give the indexing cost, including the final gcds and lookups. For each chosen table apply Frobenius by [arithmetic](1_subfields.md#7_extensions/1_subfields::lem::arithmetic). All $g$ conjugates cost $\widetilde O(g^2 B_r(n/g))$ bits, within $\widetilde O(B_r(n))$ as above. $\blacksquare$
