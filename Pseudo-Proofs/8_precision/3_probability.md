---
namespace: 8_precision/3_probability
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/4_lifting.md
  - 1_tests.md
  - 2_relations.md
---

# Recovery at the critical precision

Keep the field and the number of prescribed blocks fixed. We compare the quotient kernel with that of a uniform matrix by counting independent lists. This avoids any independence assumption on the rows of the actual matrix.

---

<a id="8_precision/3_probability::lem::moments"></a>`lem::moments` << [8_precision/1_tests::def::blocks](1_tests.md#8_precision/1_tests::def::blocks), [8_precision/1_tests::def::rows](1_tests.md#8_precision/1_tests::def::rows), [8_precision/2_relations::as::sampling](2_relations.md#8_precision/2_relations::as::sampling)

**Lemma (Independent lists).**
Suppose $N\ge r-s$ and let $H\to\infty$. Set $\Delta=N-(r-s)$ and let $D=\dim(\ker A/W)$. For $u,k\ge0$ put

$$
                 I_k(u)=\prod_{i=0}^{k-1}(q^u-q^i).
$$

Uniformly for $0\le k\le\lfloor\sqrt H/16\rfloor$ and over the prescribed fibers,

$$
 \bigl|\mathbb E I_k(D)-I_k(r-s)q^{-kN}\bigr|\le q^{-\Omega(H)}.
$$

**Proof.**
The product counts ordered independent $k$-tuples in dimension $u$, including zero choices when $k>u$ and one when $k=0$. A uniform matrix with $N$ rows on $L^r/W$ kills each such tuple with probability $q^{-kN}$. A free tuple<sup>[relation](2_relations.md#8_precision/2_relations::def::relation)</sup> has exactly this probability for our matrix by [layer](2_relations.md#8_precision/2_relations::lem::layer).

In an independent tuple which is not free mark a maximal free sublist of size $j<k$. Every remaining vector gives a relation with this sublist. Let $\lambda$ be the largest of their least heights, so $1\le\lambda<H$. There are at most $2^k$ ways to mark the positions, at most $q^{j(r-s)}$ ways to fill them and at most $q^{(j+1+s)(\lambda+1)}$ choices per remaining position by [choices](2_relations.md#8_precision/2_relations::lem::choices).

Apply [extension](2_relations.md#8_precision/2_relations::lem::extension) to one vector attaining $\lambda$. The whole tuple survives with probability at most $q^{-jN-\lambda H/16}$. This bound also covers the uniform probability since $N\ge H^2/4$ by [count](1_tests.md#8_precision/1_tests::prop::count). The absolute difference of the two probabilities is at most the same bound.

The sum of these bounds over the exceptional tuples is at most

$$
  2^k\sum_{j=0}^{k-1}\sum_{\lambda=1}^{H-1}
    q^{-j\Delta+(k-j)(j+1+s)(\lambda+1)-\lambda H/16}.
$$

For all large $H$ the positive term in the exponent is at most $2k(k+s)\lambda\le \lambda H/32$. Thus even after summation the error is $q^{-\Omega(H)}$. $\blacksquare$

---

<a id="8_precision/3_probability::thm::critical"></a>`thm::critical` << [8_precision/1_tests::def::blocks](1_tests.md#8_precision/1_tests::def::blocks), [8_precision/1_tests::def::rows](1_tests.md#8_precision/1_tests::def::rows), [8_precision/2_relations::as::sampling](2_relations.md#8_precision/2_relations::as::sampling)

**Theorem (Probability of recovery).**
Fix $q,s$ and let $H=m-2\to\infty$ under [sampling](2_relations.md#8_precision/2_relations::as::sampling). For either test put $\Delta=N-(r-s)$. Recovery is impossible when $\Delta<0$. Otherwise, uniformly in the fiber and partition,

$$
 \left|\Pr(\ker A=W)-\prod_{i=\Delta+1}^{N}(1-q^{-i})\right|
 \le q^{-\Omega(H)} .
$$

In particular, for fixed $\Delta\ge0$ the probability tends to $\prod_{i>\Delta}(1-q^{-i})$.

**Proof.**
Use [grouping](1_tests.md#8_precision/1_tests::lem::grouping) for the rank condition. For $N\ge r-s$, let $D$ and $I_k$ be as in [moments](#8_precision/3_probability::lem::moments). The number of $k$-dimensional subspaces of a $u$-dimensional space is

$$
                  G(u,k)=I_k(u)/I_k(k),
$$

since each has $I_k(k)$ ordered bases. Set $G(u,-1)=0$. For $u>0$ partition the subspaces according to whether they contain a fixed line. Those containing it correspond to subspaces of dimension $k-1$ in the quotient. Each $k$-space in the quotient has $q^k$ lifts disjoint from the line, by choosing a graph. Thus

$$
                 G(u,k)=q^kG(u-1,k)+G(u-1,k-1).
$$

Substitution cancels adjacent terms in the alternating sum

$$
 \sum_{k=0}^a (-1)^k q^{k(k-1)/2}G(u,k)
 =\begin{cases}
   1 & u=0,\\
   (-1)^a q^{a(a+1)/2}G(u-1,a) & u>0 .
 \end{cases}
$$

The even truncations bound the indicator of $u=0$ from above, the odd ones from below. Compare the expectations for $D$ and for the nullity of a uniform matrix with $N$ rows and $r-s$ columns. Use the two consecutive truncations ending at $a=\lfloor\sqrt H/16\rfloor$ and $a-1$. The coefficients multiplying the independent list counts in absolute value are

$$
 \frac{q^{k(k-1)/2}}{I_k(k)}
 =\frac{q^{-k(k+1)/2}}{\prod_{i=1}^k(1-q^{-i})}.
$$

They are summable because $\sum_{i\ge1}q^{-i}<\infty$ makes the infinite product positive. By [moments](#8_precision/3_probability::lem::moments) the two expectations agree up to $q^{-\Omega(H)}$ at each truncation. For the uniform matrix the expected list count of length $a$ is at most $q^{-a\Delta}\le1$, so its two bounds differ by $O(q^{-a(a+1)/2})=q^{-\Omega(H)}$. This proves the same accuracy for the probability of nullity zero.

Expose the columns of the uniform matrix. After $j$ independent columns the next avoids their span with probability $1-q^{j-N}$. Multiplication gives the stated finite product, including the empty case $r=s$. Since $N\to\infty$, the limit follows. $\blacksquare$

---

<a id="8_precision/3_probability::cor::precision"></a>`cor::precision` << [8_precision/1_tests::def::blocks](1_tests.md#8_precision/1_tests::def::blocks), [8_precision/1_tests::def::rows](1_tests.md#8_precision/1_tests::def::rows), [8_precision/2_relations::as::sampling](2_relations.md#8_precision/2_relations::as::sampling), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Corollary (One more order).**
Fix $q,s$ and let $r\to\infty$. Take the first precision with at least $r-1$ rows and increase it by one. For power sums and for both derivatives, respectively, this gives

$$
 m=\sqrt{\frac{2r}{1-1/p}}+O(1),
 \qquad m=\sqrt{\frac{2r}{1-1/p^2}}+O(1).
$$

Under [sampling](2_relations.md#8_precision/2_relations::as::sampling) at this final precision the failure probability is at most $q^{-\Omega(\sqrt r)}$. Given the factored fiber and $f\bmod T^m$, computing the groups costs $\widetilde O(d\sqrt r+r^\omega)$ bits.

**Proof.**
By [count](1_tests.md#8_precision/1_tests::prop::count), the row counts have quadratic parts $(1-1/p)H^2/2$ and $(1-1/p^2)H^2/2$, with remainders $O(H)$. The last layer contributes at least $H/2$ rows. Thus $\Delta\ge H/2$ and [critical](#8_precision/3_probability::thm::critical) bounds failure by

$$
                \sum_{i>\Delta}q^{-i}+q^{-\Omega(H)}
                =\frac{q^{-\Delta}}{q-1}+q^{-\Omega(H)} .
$$

By [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift) the individual lifts cost $\widetilde O(dm)$ bits. Only a rectangle of lengths $m,m$ in $T,Z$ is needed per reversed factor. The two logarithmic derivatives cost $\widetilde O(m^2)$ bits per column by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic) and series inversion. Over a fixed field, expanding the unknowns and equations in a prime field basis changes both dimensions by a constant factor. The resulting solution basis suffices for all tests of equality between coordinates. There are $O(r)$ rows, so [kernel](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::cor::kernel) and column sorting give the claim. This cost excludes the first fiber factorization, full reconstruction and certification. $\blacksquare$

---

<a id="8_precision/3_probability::rem::fixed"></a>`rem::fixed` << [8_precision/1_tests::def::rows](1_tests.md#8_precision/1_tests::def::rows)

**Remark (A fixed input).**
Let $Q$ be a power of $q$ greater than one. The polynomial $Y^Q-Y-T$ is irreducible since it is linear in $T$ with unit leading coefficient. Its fiber at zero is squarefree and contains all the roots in $L$. Each branch equals $\alpha-T$ modulo $T^Q$, by substitution and uniqueness. All rows therefore vanish for $m\le Q$, even though there is only one actual block. A fixed input need not obey the random coefficient law.
