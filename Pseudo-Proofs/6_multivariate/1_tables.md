---
namespace: 6_multivariate/1_tables
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/4_lifting.md
---

# Tables of bounded total degree

The number of variables may grow. We keep a list of the positive coordinates of each exponent vector. This lets us omit every one-element column in a sequence of univariate changes of basis.

---

<a id="6_multivariate/1_tables::def::dense"></a>`def::dense` << [1_arithmetic/1_model::def::input](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Definition (Multivariate input and time).**
Let $K$ be given in one power basis over its prime field $\mathbb F_p$, with $p$ given in binary. Set $M=\lceil\log_2|K|\rceil$. For $r\ge3$ variables supply the coefficients of a nonzero polynomial $F\in K[X_1,\ldots,X_r]$ of total degree $d$. Write

$$
B_s(h)=\binom{h+s}{s}\qquad(s,h\ge0).
$$

A degree bound $h$ in $s$ variables uses all $B_s(h)$ slots, including the constant term. We use lexicographic order for normalization in the original coordinates. As for [input](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), constants are returned directly. Take $d\ge1$ below.

Use the bit model of [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time) with $\widetilde O$ suppressing fixed powers of $\log_2(B_r(d)+M+2)$ throughout the multivariate computation. There is no relation required between $M,d,r$. For table arithmetic, let $\ell$ be the bit length of one coefficient over the current finite field, using one power basis or a fixed number of layers. We use fields large enough to supply $d+1$ distinct nodes.

---

<a id="6_multivariate/1_tables::lem::sizes"></a>`lem::sizes` << [def::dense](#6_multivariate/1_tables::def::dense)

**Lemma (Table lengths).**
For $h\ge1$ and $s\ge1$,

$$
\min(s,h)\le \log_2 B_s(h),\qquad
h B_{s-1}(h)\le \min(s,h)B_s(h).
$$

For $s\ge2$ we also have $h^2 B_{s-2}(h)\le\min(s,h)^2B_s(h)$. If the positive integers $h_i$ sum to at most $h$, then $\sum_i B_s(h_i)\le2B_s(h)$. For $1\le a\le h$ and $s\ge2$,

$$
\frac{B_s(a)}{B_s(h)}
\le \frac{(a+1)(a+2)}{(h+1)(h+2)}
\le 6(a/h)^2 .
$$

**Proof.**

The table contains all zero-one exponents supported on the first $\min(s,h)$ axes. The ratios for removing one or two axes, including the factors $h$ or $h^2$, are

$$
\frac{hs}{h+s},\qquad \frac{h^2s(s-1)}{(h+s)(h+s-1)}.
$$

These give the stated inequalities. For the remaining bounds use

$$
\frac{B_s(a)}{B_s(h)}=\prod_{j=1}^s\frac{a+j}{h+j}.
$$

Keeping the first term gives the sum bound since $\sum_i(h_i+1)\le 2h$. Keeping two terms gives the last bound. $\blacksquare$

---

<a id="6_multivariate/1_tables::lem::grid"></a>`lem::grid` << [def::dense](#6_multivariate/1_tables::def::dense)

**Lemma (Evaluation and interpolation).**
In $s\le r$ variables of total degree at most $h\le d$, choose distinct field elements $x_0,\ldots,x_h$. Evaluation and interpolation on

$$
\bigl\{(x_{\alpha_1},\ldots,x_{\alpha_s}):\alpha_i\ge0,\ \textstyle\sum_i\alpha_i\le h\bigr\}
$$

cost $\widetilde O(\ell B_s(h))$ bits each. The same bound holds for multiplication if the sum of the two input degree bounds is at most $h$.

**Proof.**

1. **Indexing.**
   For $s=0$ or $h=0$ the table consists of a single entry. Otherwise we can obtain $h+1$ distinct nodes from the first $h+1$ power basis indices. Each exponent vector has at most $\min(s,h)$ positive coordinates. Their indices and exponents take only a polylogarithmic number of bits by [sizes](#6_multivariate/1_tables::lem::sizes).

   Enumerate supports in increasing index order. A depth-first traversal appends a larger index and a positive exponent within the remaining budget, stopping immediately at budget zero. Each partial vector is visited once and is itself an output. Sorting the list by the prescribed dense order gives the correspondence with the coefficient array.

   For each axis, group entries with the other exponents fixed into columns. Generate a column only from its positive indices, inserting the term of index zero once. Each nontrivial column has length at most twice the number of its positive indices. The sum of all such lengths over all axes is at most

   $$
   2\sum_{|\alpha|\le h}\#\{i:\alpha_i>0\}\le 2B_s(h)\log_2 B_s(h).
   $$

   Sorting by axis and by the remaining exponent list identifies these columns and their addresses. A point uses the same sparse index, with default coordinate $x_0$.

2. **Changes of basis.**
   Use the lower set algorithm of [Grid](../references.md#references::ref::Grid). On a column of length $v$, the Newton basis consists of $\prod_{i<j}(X-x_i)$ for $0\le j<v$, with indices starting at zero. To find Newton coefficients, divide by the product for the first half of the nodes. Recurse on the remainder for the first half and on the quotient for the second half. The reverse procedure multiplies the second result by that product and adds the first. By [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic) both directions cost $\widetilde O(\ell v)$ bits.

   First change all axes from powers to Newton bases. This only decreases exponents. Then evaluate one axis at a time. Position $i$ on a column uses only Newton indices at most $i$ because higher basis polynomials vanish there. All entries required at a final point are therefore present in the lower set. The column maps are invertible, with inverse given by univariate interpolation and conversion to Newton coefficients. Reverse the sequence to interpolate. All one-element maps are identities. The column length bound proves both costs. Pointwise multiplication followed by interpolation proves the product bound. $\blacksquare$

---

<a id="6_multivariate/1_tables::lem::coordinates"></a>`lem::coordinates` << [def::dense](#6_multivariate/1_tables::def::dense)

**Lemma (Line and plane coordinates).**
For $1\le h\le d$, a degree $h$ table in $r$ variables admits the substitution

$$
 X_1=\nu_1+Y,\qquad X_j=\nu_j+b_jY+T_j\quad(2\le j\le r)
$$

and its inverse in $\widetilde O(\ell B_r(h))$ bits. In the same bound one may restrict to $T=0$ or to $T_j=\eta_j x$ for all $j\ge2$, where $T=(T_2,\ldots,T_r)$.

**Proof.**

First translate the original coordinates by $\nu$ and then relabel $X_1$ as $Y$ and the other variables as $T_j$. Translations are univariate column operations, with the length bound of [grid](#6_multivariate/1_tables::lem::grid).

For the shear in $T_j$, fix all other exponents except that of $Y$, and fix the sum $v$ of the $T_j,Y$ exponents. On this homogeneous column the substitution is univariate translation by $b_j$ after setting $Y=1$, followed by homogenization back to degree $v$. Each nontrivial column has at least half its terms of positive $T_j$ exponent. Summing over $j$ thus obeys the same length bound. Invert the operations in reverse order. Both directions use the translation cost of [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic).

For plane restriction send each $T^\alpha$ to $\eta^\alpha x^{|\alpha|}$ using just the positive indices and binary powering. The output fits in the degree $h$ table. The line restriction reads the constant term in $T$. $\blacksquare$

---

<a id="6_multivariate/1_tables::lem::series"></a>`lem::series` << [def::dense](#6_multivariate/1_tables::def::dense)

**Lemma (Truncated products and monic division).**
In $s$ variables $T$ let $\mathfrak m$ be the ideal they generate. Work modulo $\mathfrak m^{a+1}$ for $0\le a\le d$ and $1\le s<r$. With an extra variable $Y$ of degree $O(h)$ for $1\le h\le d$, products and monic division with remainder in $Y$ cost

$$
\widetilde O\bigl(\ell h B_s(a)\bigr)
$$

bits. In particular, for total degree at most $h$ in $r$ variables, division by a monic polynomial whose $Y$-degree equals its total degree costs $\widetilde O(\ell B_r(h))$ bits and returns the exact quotient and remainder.

**Proof.**

1. **Truncation.**
   For $a=0$ use univariate arithmetic. Otherwise number the $T$ variables from $1$ to $s$ for this calculation and set $T_s=W$, $T_i=W Z_i$ for $i<s$. The coefficient of $W^j$ has degree at most $j$ in $Z$, and the exponent of $T_s$ can be recovered from $j$ and the other exponents.

   Evaluate each such coefficient, for each power of $Y$, on the degree $a$ grid in $s-1$ variables. At each point multiply the polynomials in $W,Y$ and discard powers of $W$ above $a$. Each retained coefficient of $W^j$ in the product still has $Z$-degree at most $j$. Interpolation therefore recovers it exactly.

   By [grid](#6_multivariate/1_tables::lem::grid) and rectangular [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic), the cost is $\widetilde O(\ell h(a+1) B_{s-1}(a))$ bits, within the bound by [sizes](#6_multivariate/1_tables::lem::sizes). For monic division in $Y$ reverse the divisor, invert its series to the needed length by Newton doubling from constant term one, and multiply back to obtain the remainder. This uses only products of the indicated sizes and additions.

2. **Exact division.**
   Use $s=r-1$ and $a=h$. In ordinary long division, cancelling a term of highest $Y$-degree cannot increase total degree because the divisor has total degree equal to its $Y$-degree. The quotient and remainder therefore both have total degree at most $h$. Their reductions modulo $\mathfrak m^{h+1}$ determine them and coincide with the result of monic division over the truncated ring by uniqueness. Now $h B_{r-1}(h)\le B_r(h)\log_2 B_r(h)$ by [sizes](#6_multivariate/1_tables::lem::sizes). $\blacksquare$

---

<a id="6_multivariate/1_tables::lem::lifting"></a>`lem::lifting` << [def::dense](#6_multivariate/1_tables::def::dense)

**Lemma (Lifting groups from a line).**
Let $S(T,Y)$ be monic of $Y$-degree $h$ with $1\le h\le d$ and $r-1$ transverse variables $T$. Given pairwise coprime monic polynomials of positive degree with product $S(0,Y)$, there are unique monic lifts of the same $Y$-degrees with product $S$ modulo $\mathfrak m^{a+1}$, where $\mathfrak m=(T_2,\ldots,T_r)$ and $0\le a\le d$. Given the input at this precision, all lifts cost $\widetilde O(\ell h B_{r-1}(a))$ bits.

**Proof.**

Use a balanced tree on the list of factors. At a node with prescribed product $A$, start a binary lift with the two child products $U,V$ and an inverse $I$ of $V$ modulo $U$ at $T=0$. The calculation for [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift) uses only the vanishing of products of two errors at the next precision. Indeed, given precision $\mathfrak m^j$, work modulo $\mathfrak m^{\min(2j,a+1)}$ and set

$$
W=A-UV,\qquad U_1=IW\bmod U,\qquad V_1=(W-VU_1)/U.
$$

The division is exact because $W$ is in $\mathfrak m^j$ and $VI\equiv1$ modulo $U$ at the old precision. Both corrections are in $\mathfrak m^j$ and have $Y$-degrees below those of their respective factors. Their product vanishes at the new precision. The equation modulo $U$ uniquely determines $U_1$, hence also $V_1$. Replace the pair by $U+U_1,V+V_1$ and reduce $I(2-VI)$ modulo the updated $U$, using the updated $V$. Its inverse error is the square of the previous error for this pair, which was zero at the old precision.

At each depth the $Y$-degrees sum to $h$. The initial products and inverses over the field use $\widetilde O(\ell h)$ bits by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic). All doubling steps, even charged at full precision, have the stated total cost by [series](#6_multivariate/1_tables::lem::series). A single factor needs no lifting operations. $\blacksquare$
