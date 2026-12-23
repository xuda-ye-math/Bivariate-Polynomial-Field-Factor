---
namespace: 8_precision/2_relations
imports:
  - 1_tests.md
---

# Relations among labels

We expose the coefficients one order at a time. A polynomial relation among a few label vectors accounts for a possible loss of conditional rank.

---

<a id="8_precision/2_relations::as::sampling"></a>`as::sampling` << [8_precision/1_tests::def::blocks](1_tests.md#8_precision/1_tests::def::blocks), [8_precision/1_tests::def::rows](1_tests.md#8_precision/1_tests::def::rows)

**Assumption (Random coefficients).**
Fix the fiber and its prescribed partition. In every $f_b$ sample the coefficients of $T^tY^i$ for $t\ge1$, $i\ge0$, $t+i\le h_b$ independently and uniformly in $L$, independently between blocks. Suppose $H=m-2\ge1$ and $h_b\ge H$ for every block containing at least two local factors.

A singleton block has zero column by [grouping](1_tests.md#8_precision/1_tests::lem::grouping). We may omit all such columns and blocks, leaving $r-s$ unchanged. In this file $s$ bounds the number of remaining blocks. If none remain, recovery is certain.

---

<a id="8_precision/2_relations::def::relation"></a>`def::relation` << [8_precision/1_tests::def::blocks](1_tests.md#8_precision/1_tests::def::blocks), [8_precision/1_tests::def::rows](1_tests.md#8_precision/1_tests::def::rows)

**Definition (Relations).**
Work in $L^r/W$. On block $b$ represent a label $v$ by the residue $v_b$ modulo $g_b$ that takes the corresponding scalar value modulo each local factor. Changing the representative adds a constant on each block.

A relation of height at most $a$ on $v_1,\ldots,v_j$ consists of polynomials $P_i,C_b\in L[Y]$ of degrees at most $a$ such that the $P_i$ are not all zero and

$$
             \sum_{i=1}^j P_i v_{i,b}\equiv C_b\pmod {g_b}
             \quad\text{for all }b.
$$

Its existence is unchanged by adding block constants. Call a list free if it has no relation of height below $H$. The empty list is free. Relations of height zero are exactly scalar dependencies in the quotient.

---

<a id="8_precision/2_relations::lem::layer"></a>`lem::layer` << [as::sampling](#8_precision/2_relations::as::sampling), [def::relation](#8_precision/2_relations::def::relation), [8_precision/1_tests::def::rows](1_tests.md#8_precision/1_tests::def::rows)

**Lemma (Conditional rank).**
At $t=\ell+1$ with $1\le\ell\le H$, condition on all block coefficients of smaller $T$ order. The test outputs on a fixed list are affine in the new coefficients. Dependencies of their linear parts are precisely the relations of height at most $\ell-1$ with $P_i$ supported on the powers $Y^{k-1}$ tested on $v_i$ at this order, together with the zero relation. In particular a free list of length $j$ lies in $\ker A/W$ with probability $q^{-jN}$.

**Proof.**
Changing $[T^t]f_b$ by $D_b$ of degree at most $h_b-t$ changes $[T^t]x_\alpha$ by $-D_b(\alpha)/g_b'(\alpha)$ for each root of $g_b$. This follows by substitution modulo $T^{t+1}$. A negative degree bound allows only zero. By [variation](1_tests.md#8_precision/1_tests::lem::variation) the change in the entry for the label $v_i$ and the exponent $k$ is

$$
 -\gamma\sum_b\sum_{g_b(\alpha)=0}
       \frac{\alpha^{k-1}v_{i,b}(\alpha)D_b(\alpha)}{g_b'(\alpha)}.
$$

No product of two changes reaches order $t$. Absorb the nonzero $\gamma$ into the row weights to obtain the coefficients of $P_i$.

By interpolation, $\sum_{g_b(\alpha)=0}U(\alpha)/g_b'(\alpha)$ is the coefficient of $Y^{h_b-1}$ in the remainder of $U$ modulo $g_b$. The multiplication pairing with this functional is nondegenerate. Pair a nonzero remainder of degree $u$ with $Y^{h_b-1-u}$. The annihilator of all $D_b$ contains the remainders of degree at most $\ell-1$ by the product degree bound. The annihilator has dimension $h_b-(h_b-\ell)=\ell$, even if $\ell=h_b$, so these remainders exhaust it. This proves the dependency criterion, since the $D_b$ vary independently and the remainder of degree below $h_b$ is unique.

For a free list the affine output at each order is uniform on the whole output space for every history. Multiplying the conditional probabilities of zero proves the formula. $\blacksquare$

---

<a id="8_precision/2_relations::lem::choices"></a>`lem::choices` << [as::sampling](#8_precision/2_relations::as::sampling), [def::relation](#8_precision/2_relations::def::relation)

**Lemma (Counting extensions).**
Fix a free list of length $j$. For $0\le a<H$ at most $q^{(j+1+s)(a+1)}$ extra vectors create a relation of height at most $a$.

**Proof.**
There are at most $q^{(j+1)(a+1)}$ choices of the polynomial coefficients on the labels. The coefficient $P$ of the extra label is nonzero by freedom. On block $b$ let $e=\deg\gcd(P,g_b)$. Compatibility fixes $C_b$ modulo this gcd. There are at most $q^{a+1-e}$ such remainders and at most $q^e$ preimages of each under multiplication by $P$ in the residue ring. Indeed its kernel consists of the multiples of $g_b/\gcd(P,g_b)$. Restriction to local labels and passage to classes can only decrease the count. $\blacksquare$

---

<a id="8_precision/2_relations::lem::extension"></a>`lem::extension` << [as::sampling](#8_precision/2_relations::as::sampling), [def::relation](#8_precision/2_relations::def::relation), [8_precision/1_tests::def::rows](1_tests.md#8_precision/1_tests::def::rows)

**Lemma (One further vector).**
Suppose appending a vector $v$ to a free list of length $j$ gives an independent list with a relation of least height $\lambda<H$. For either test the probability that this enlarged list lies in $\ker A/W$ is at most

$$
                     q^{-jN-\lambda H/16}.
$$

**Proof.**
We have $\lambda\ge1$. Keep the entire chosen test on the free list. On $v$ it suffices to retain the power sums. At layer $\ell$ these give $b(\ell)=\ell-\lfloor\ell/p\rfloor$ further rows. The old rows have full conditional rank throughout by [layer](#8_precision/2_relations::lem::layer).

For $\ell\le\lambda$ every additional row increases the rank. When $\lambda\ge H/4$, the gain is at least $\sum_{\ell=1}^\lambda\ell/2\ge\lambda H/16$.

Now let $\lambda<H/4$. Fix one shortest relation, including its block remainders. Compare it to any nonzero dependency at layer $\ell\le H-\lambda$. The coefficients of $v$ in the two relations are nonzero. Eliminate $v$ by cross multiplication. The resulting coefficients on the free list vanish, since their degrees are at most $\ell-1+\lambda<H$. All resulting remainders vanish as polynomials, since their degrees are below $h_b$. Thus the two tuples of polynomials are proportional over $L(Y)$.

They are in fact related by polynomial multiplication. Divide the component of the second tuple corresponding to a degree $\lambda$ component of the shortest one by that component. Subtract the quotient times the shortest tuple. The difference still satisfies every congruence and lies on the same rational line. If nonzero, its selected component has degree below $\lambda$, so all components do. Its coefficient on $v$ would be nonzero, contradicting minimality.

For $\ell>\lambda$ the multiplier therefore has degree at most $\ell-1-\lambda$. Projecting a dependency to the coefficient of $v$ is injective. Its possible leading degrees lie in an interval of length $\ell-\lambda$ and exclude $-1$ modulo $p$, since on $v$ we use only power sums. An echelon basis has distinct leading degrees. Hence the dimension of the dependency space is at most $b(\ell-\lambda)$, with $b(u)=0$ for $u\le0$.

Summing the additional ranks through layer $H-\lambda$ gives at least

$$
 \sum_{\ell=1}^{H-\lambda}\bigl(b(\ell)-b(\ell-\lambda)\bigr)
 =\sum_{\ell=H-2\lambda+1}^{H-\lambda} b(\ell)
 \ge \lambda(H-2\lambda)/2\ge\lambda H/4 .
$$

At every layer an affine test of rank $u$ on uniform coefficients vanishes with conditional probability at most $q^{-u}$, even when inconsistent. The product of these bounds gives the result. $\blacksquare$
