---
namespace: 8_precision/1_tests
imports:
  - ../1_arithmetic/4_lifting.md
---

# Truncated logarithmic derivatives

We ask how many coefficients of the local factors suffice to group them on a given line. The lifting variable is $T$. For the probability statements take kernels over the coefficient field $L=\mathbb F_q$ of characteristic $p$.

---

<a id="8_precision/1_tests::def::blocks"></a>`def::blocks` << [1_arithmetic/4_lifting::def::fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber)

**Definition (Prescribed blocks).**
Fix monic polynomials $g_1,\ldots,g_s$ of positive degrees $h_1,\ldots,h_s$ in $L[Y]$ with squarefree product. Its $r$ distinct monic irreducible factors form a regular fiber at $T=0$. The factors of each $g_b$ form one prescribed block.

Take $f=\prod_b f_b$ with $f_b(0,Y)=g_b$ and total degree $h_b$. Thus $f_b$ is monic in $Y$. Write $d=\sum_b h_b$. Let $W\subset L^r$ consist of the labels constant on each prescribed block. A block may still split in the actual factorization.

---

<a id="8_precision/1_tests::def::rows"></a>`def::rows` << [def::blocks](#8_precision/1_tests::def::blocks)

**Definition (Two linear tests).**
Use precision $m\ge2$, retaining orders $0,\ldots,m-1$. For the monic lift $F_i$ of the $i$th local factor put

$$
 B_i=Z^{\deg_Y F_i} F_i(T,1/Z)\pmod {T^m}.
$$

Its constant term in $Z$ is one. For $1\le k<t<m$ use the following entry of column $i$.

$$
 [T^t Z^k]\,\begin{cases}
 -Z(B_i)_Z/B_i & p\nmid k,\\
 -T(B_i)_T/B_i & p\mid k,\ p\nmid t .
 \end{cases}
$$

The power sum test uses only the first case. The test with both derivatives uses both cases. Both omit pairs divisible by $p$ in both coordinates. The operator $T\partial_T$ preserves the ideal $(T^m)$. Write $A$ for the chosen matrix, $N$ for its row count and $H=m-2$.

With a basis of $\ker A$ written as rows, group equal columns. Recovery means that the resulting partition agrees exactly with the prescribed blocks.

---

<a id="8_precision/1_tests::lem::grouping"></a>`lem::grouping` << [def::blocks](#8_precision/1_tests::def::blocks), [def::rows](#8_precision/1_tests::def::rows)

**Lemma (Grouping and certification).**
Both kernels contain $W$. Recovery is equivalent to $\operatorname{rank} A=r-s$. The groups refine the partition into actual irreducible factors. One group certifies irreducibility. Otherwise the groups can be certified by lifting their products on the first fiber to precision $d+1$ and checking that each representative has total degree equal to its $Y$ degree.

**Proof.**
By [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift), the product of the $B_i$ in a block is the reversal of $f_b$ modulo $T^m$. It has support $t\le k$ by total degree. This support is closed under addition of exponents, so the inverse and both logarithmic derivatives have the same restriction. Logarithmic derivatives add under multiplication. This proves containment.

Every actual monic factor has total degree equal to its $Y$ degree, since both degrees add in products and agree for $f$. The same argument applies to its indicator. Distinct prescribed blocks and distinct actual factors are therefore separated. Equality of columns within all prescribed blocks means precisely $\ker A\subseteq W$. Now $\dim W=s$ gives the rank criterion.

Within an actual factor, multiply the certified group representatives. They agree with that factor modulo $T^{d+1}$ by uniqueness of lifting. On passing the degree checks the product has total degree at most $d$, hence agrees exactly. Irreducibility forces one group in this factor. Conversely the actual grouping passes every check. A rejection permits further lifting or a return to the general factorization algorithm. $\blacksquare$

---

<a id="8_precision/1_tests::prop::count"></a>`prop::count` << [def::rows](#8_precision/1_tests::def::rows)

**Proposition (Row counts).**
For the power sums and for both derivatives, respectively, the row counts are

$$
 N=\sum_{\ell=1}^H\bigl(\ell-\lfloor\ell/p\rfloor\bigr),
 \qquad
 N=\binom{H+1}{2}-\binom{\lfloor(H+1)/p\rfloor}{2}.
$$

**Proof.**
At $t=\ell+1$ the first test uses the integers from $1$ to $\ell$ prime to $p$. The second uses the entire triangle except for the pairs $(k,t)$ divisible by $p$ in both coordinates. Dividing those pairs by $p$ gives the subtracted triangle. $\blacksquare$

---

<a id="8_precision/1_tests::lem::variation"></a>`lem::variation` << [def::blocks](#8_precision/1_tests::def::blocks), [def::rows](#8_precision/1_tests::def::rows)

**Lemma (Variation of a row).**
Over a splitting field let $x_\alpha(T)$ be the lifted root with constant term $\alpha$. Its contributions to the two coefficients of $Z^k$ are $x_\alpha^k$ and $T x'_\alpha x_\alpha^{k-1}$. For a first variation $\delta x_\alpha$, the corresponding change at order $t$ is

$$
 \gamma [T^t]\, x_\alpha^{k-1}\delta x_\alpha,\qquad
 \gamma=\begin{cases} k & p\nmid k,\\ t & p\mid k,\ p\nmid t.\end{cases}
$$

**Proof.**
Each reversed linear factor is $1-x_\alpha Z$. Expand its two logarithmic derivatives by the geometric series. In the second case the first variation equals $T\partial_T(x_\alpha^{k-1}\delta x_\alpha)$. This gives the factor $t$ even when $p$ divides $k$. $\blacksquare$

---

<a id="8_precision/1_tests::prop::generic"></a>`prop::generic` << [def::blocks](#8_precision/1_tests::def::blocks), [def::rows](#8_precision/1_tests::def::rows)

**Proposition (Generic rank).**
With the fiber and partition fixed, the rank equals $\min(N,r-s)$ on a nonempty Zariski open subset of the remaining block coefficients over $\overline L$. Here rank is taken over $\overline L$ after extending scalars. Columns still collect the roots of the original irreducibles over $L$.

**Proof.**
The upper bound follows from [grouping](#8_precision/1_tests::lem::grouping) and the row count. Successive solution at a simple root divides only by the fixed nonzero derivative $g_b'(\alpha)$. Thus the entries are polynomial in the remaining coefficients. It suffices to exhibit a nonzero minor of size $u=\min(N,r-s)$. Assume $u>0$.

Choose one geometric root per local irreducible. In each block reserve distinct parents and a further terminal root for a directed path, using $u$ parents altogether. This is possible since the total capacity is $r-s$. The order of the parents will be specified below. Give every geometric root an independent slope $b_\alpha$ and set $L_\alpha=\alpha+b_\alpha T$. Specialize the block of $g_b$ to

$$
 f_b=\prod_{\alpha:\,g_b(\alpha)=0}(Y-L_\alpha)
   +\epsilon T^2\sum_{(\alpha,\beta)\ \mathrm{in\ the\ path}}
         \prod_{\substack{\gamma:\,g_b(\gamma)=0\\\gamma\ne\alpha,\beta}}(Y-L_\gamma).
$$

This respects both the fiber and the degree. At $\epsilon=0$ all rows vanish. From one edge the root variations at its endpoints are $-T^2/(L_\alpha-L_\beta)$ and its negative. Set

$$
 x=\frac{b_\beta-b_\alpha}{\alpha-\beta},\qquad y=\alpha x+b_\alpha=\beta x+b_\beta.
$$

By [variation](#8_precision/1_tests::lem::variation), the edge contributes to the row on labels $z$ the expression

$$
 -\frac{\gamma}{\alpha-\beta} x^{t-k-1}y^{k-1}(z_\alpha-z_\beta).
$$

Indeed $[T^{t-2}]\,L_\alpha^{k-1}/(1-xT)=x^{t-k-1}y^{k-1}$ since $t-2\ge k-1$. Here $z_\alpha$ is the label of the original local factor containing $\alpha$.

The edge differences are independent on a union of disjoint paths. We need only make the evaluation matrix of $x^{e-a}y^a$ invertible, where $e=t-2$ and $a=k-1$. Select the lowest $u$ row degrees, allowing a partial last degree. Assign the parents in decreasing order of degree. At degree $e$ at least $e+1$ parents remain, since every smaller degree needs at least one row. On these distinct parent roots the allowed powers $X^a$ have independent evaluation columns by interpolation. Choose a nonsingular minor of the required size, keeping its rows and powers, and remove the chosen parents.

Order the edges by this assignment. Within each block connect the parents in reverse order and finish at the terminal root. The child slope of an edge occurs in no later edge. In an entry of row degree $e$, the coefficient of the child slope to power $e$ is $\alpha^a/(\alpha-\beta)^e$, independent of the parent slope.

In order, extract from the determinant each child slope to its assigned degree. The largest remaining degree is needed at each step. The extracted coefficient is the product of the chosen minors up to sign and nonzero column factors. Thus the first variation has rank $u$. A corresponding minor of the original matrix has nonzero coefficient of $\epsilon^u$. $\blacksquare$
