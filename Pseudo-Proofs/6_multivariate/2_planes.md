---
namespace: 6_multivariate/2_planes
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../2_geometry/1_shear.md
  - 1_tables.md
---

# A plane section and its common line

Use total degree tables<sup>[dense](1_tables.md#6_multivariate/1_tables::def::dense)</sup>. In each trial we choose a plane through a line on which degrees are preserved. The plane factorization supplies the groups of roots on this line.

---

<a id="6_multivariate/2_planes::def::section"></a>`def::section` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense)

**Definition (A random section).**
Let $L=\mathbb F_q$ contain $K$ and satisfy $q>(3d+2)^{1000}$. Give $L$ in a single power basis over $\mathbb F_p$. Write $\ell=\lceil\log_2 q\rceil$. Choose all the entries of $\nu,b,\eta$ occurring below independently and uniformly in $L$. The change of coordinates, line and plane are

$$
X_1=\nu_1+Y,\qquad X_j=\nu_j+b_jY+T_j\quad(2\le j\le r),
\qquad T=0,\qquad T=\eta x.
$$

Here $T=(T_2,\ldots,T_r)$ and $\eta=(\eta_2,\ldots,\eta_r)$. Discard a zero $\eta$. A polynomial has full degree in $Y$ if its $Y$-degree equals its total degree. We make such a polynomial monic in $Y$ by dividing by a scalar. Write $S_0=S(0,Y)$ for the line restriction in the new coordinates.

---

<a id="6_multivariate/2_planes::lem::good"></a>`lem::good` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [def::section](#6_multivariate/2_planes::def::section)

**Lemma (Preservation of the geometric factors).**
For a squarefree polynomial of degree $1\le h\le d$ over $L$, except with probability $O(h^4/q)$ the section has all the following properties. Each absolute factor has full degree in $Y$ and nonzero $Y$ derivative. The line restriction of the polynomial is squarefree, the plane has $\eta\ne0$, and the absolute factors restrict to distinct absolute factors on the plane, up to scalars. The ordinary factors over $L$ then restrict to the ordinary factors over $L$ on the plane.

**Proof.**

1. **The line.**
   The orbit argument of [orbit](../1_arithmetic/1_model.md#1_arithmetic/1_model::lem::orbit) applies in any number of variables. Over a finite field the product over each coefficient Frobenius orbit of normalized absolute factors descends, and repetitions would descend as well. Thus the geometric factors of the given squarefree polynomial are distinct.

   For a factor $P$ of degree $a$, its top form evaluated at $(1,b)$ is a nonzero polynomial in $b$ of degree at most $a$. Homogeneity ensures that setting the first coordinate to one preserves the other exponent indices. The condition that

   $$
   P_{X_1}+\sum_{j=2}^r b_j P_{X_j}
   $$

   vanish identically imposes at least one nonzero affine equation. Otherwise all partials vanish and $P$ is a $p$-th power over the algebraic closure. By [zeros](../2_geometry/1_shear.md#2_geometry/1_shear::lem::zeros), the two failures over all factors cost at most $2h/q$.

   Fix a remaining direction and first use zero translation. In the resulting coordinates each factor is monic up to a scalar and separable in $Y$. The resultant of the product with its $Y$ derivative is nonzero and has degree at most $2h^2$ in $T$ by the Sylvester determinant. The line after translation comes from substituting $T_j=\nu_j-b_j\nu_1$ and translating $Y$ by $\nu_1$. Conditional on $\nu_1$, these transverse values are independent and uniform. The probability of a repeated root is at most $2h^2/q$.

2. **The plane.**
   Apply [Kaltofen](../references.md#references::ref::Kaltofen) to each absolute factor over the algebraic closure, with the sampling set $L$. In the displayed coordinates, for degree $a\ge2$ the excluded polynomial in $\nu,b$ has degree at most $2a^2$. Outside its zero set the excluded polynomial in $\eta$ has degree at most $3a^4/2$. Both polynomials are nonzero. A linear factor already stays linear under the full degree condition. The union bound, including $\Pr(\eta=0)\le1/q$, gives $O(h^4/q)$ since the degrees sum to $h$.

   On this event distinct factors remain distinct because the line restriction is squarefree. Restriction commutes with coefficient Frobenius, after monic normalization in $Y$. It therefore identifies the two sets of geometric factors with their Frobenius actions. Their orbit products are the ordinary factors over $L$. $\blacksquare$

---

<a id="6_multivariate/2_planes::lem::recovery"></a>`lem::recovery` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [def::section](#6_multivariate/2_planes::def::section)

**Lemma (Recovery from a plane factorization).**
Let $S(T,Y)$ be monic of full degree $h$ in $Y$, $1\le h\le d$, with $S_0$ squarefree. Given the ordinary factorization of $S(\eta x,Y)$ over $L$, one can return the ordinary factors of $S$ or reject, in $\widetilde O(\ell B_r(h))$ bits. The test accepts whenever the ordinary factors of $S$ remain irreducible on the plane.

**Proof.**

Make the plane factors monic in $Y$ and call them $A_i$. They have full degree, since both total and $Y$ degrees add and their sums equal $h$. Their restrictions $A_i(0,Y)$ retain these degrees, are pairwise coprime and occur once, since their product is $S_0$.

Lift these groups from the line modulo $(T_2,\ldots,T_r)^{h+1}$ by [lifting](1_tables.md#6_multivariate/1_tables::lem::lifting). Take the representatives $P_i$ of transverse degree at most $h$. Require

$$
\deg P_i=\deg A_i,\qquad P_i(\eta x,Y)=A_i(x,Y)
$$

for every $i$. On success the product of the $P_i$ equals $S$ exactly. Indeed the congruence from lifting holds and the product has total degree $h$. Each $P_i$ is irreducible over $L$ because every nonconstant factor of a monic full degree polynomial retains its positive degree on the plane. A factorization would contradict the irreducibility of $A_i$.

If all ordinary factors remain irreducible, their monic forms solve the prescribed lifting problem. Uniqueness recovers them, including the case of only one factor. The lift costs $\widetilde O(\ell h B_{r-1}(h))$ bits. After checking the degrees we copy only the smaller tables of the $P_i$ and use [coordinates](1_tables.md#6_multivariate/1_tables::lem::coordinates) for the plane restrictions. Both costs lie within the stated bound by [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes). $\blacksquare$

---

<a id="6_multivariate/2_planes::lem::derivative"></a>`lem::derivative` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [def::section](#6_multivariate/2_planes::def::section)

**Lemma (Recovering the gcd with the derivative).**
Let $S$ be monic of full degree $h$ in $Y$ and put $A=S_Y$. Suppose $1\le h\le d$ and $A_0\ne0$. Define

$$
G_0=\gcd(S_0,A_0)
$$

with monic normalization. In $\widetilde O(\ell B_r(h))$ expected bits one can compute $G=\gcd(S,A)$ with line restriction $G_0$, or reject. The test accepts if the actual gcd restricts to $G_0$. On acceptance $R=S/G$ has a squarefree line restriction.

**Proof.**

1. **Producing a candidate.**
   If $G_0=1$, take $G=1$ without lifting. In the remaining case $0<\deg G_0<h$. Choose a uniform $\lambda\in L$ until the monic polynomials

   $$
   G_0,\qquad (S_0+\lambda A_0)/G_0
   $$

   are coprime. At a root of $G_0$ the two polynomials $S_0/G_0,A_0/G_0$ cannot both vanish, so at most one value of $\lambda$ fails there. The probability of failure is at most $h/q$.

   Use this pair to lift $S+\lambda A$ by [lifting](1_tables.md#6_multivariate/1_tables::lem::lifting) to transverse degree $h$. Let $G$ be the first lifted factor in its usual representative. Require $\deg G=\deg G_0$ and check that it divides both $S$ and $A$ by [series](1_tables.md#6_multivariate/1_tables::lem::series).

2. **Certification.**
   Every common divisor divides $S$, so it can be made monic of full degree in $Y$ and then retains its degree on the line. Its degree is at most $\deg G_0$. Thus the tests certify the monic gcd. Conversely, if the actual gcd restricts to $G_0$, it divides $S+\lambda A$ with the prescribed line factor and its complement. Both have total degree at most $h$. Uniqueness of the lift gives acceptance.

   Since $A_0=(S_0)'$, the quotient $R_0=S_0/G_0$ is squarefree. At a root of multiplicity $j$ the derivative has order $j-1$ if $p\nmid j$ and at least $j$ otherwise. The nonzero derivative ensures that $R_0$ is nonconstant. The two divisions and the lift have the stated cost by [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes), including the univariate operations and retries. $\blacksquare$

---

<a id="6_multivariate/2_planes::lem::multiplicities"></a>`lem::multiplicities` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [def::section](#6_multivariate/2_planes::def::section)

**Lemma (One digit of each multiplicity).**
In the setting of [derivative](#6_multivariate/2_planes::lem::derivative) suppose the gcd test has accepted. Given the ordinary factorization $R=\prod_i P_i$, make the $P_i$ monic in $Y$. In $\widetilde O(\ell B_r(h))$ bits one can find the least positive residues $j_i$ modulo $p$ of the multiplicities of $P_i$ in $S$, divide $S$ by $\prod_i P_i^{j_i}$, and test whether the quotient is a $p$-th power. The test succeeds exactly when every irreducible factor of multiplicity prime to $p$ in $S$ occurs in $R$.

**Proof.**

Write the monic irreducible factors of $S$ as $P$ and their multiplicities as $m_P$. In the derivative the order at $P$ is $m_P-1$ if $p\nmid m_P$ and $P_Y\ne0$. Indeed the term obtained by differentiating $P^{m_P}$ has this order since the nonzero $P_Y$ has smaller degree than $P$. Otherwise the order is at least $m_P$. Thus $R$ is exactly the product of the factors satisfying the two conditions, each once, and

$$
\frac{A}{G}=R\sum_j m_{P_j}\frac{(P_j)_Y}{P_j}
       \equiv m_{P_i}R_Y\pmod{P_i}
$$

for each $i$, with the sum interpreted after cancelling the indicated divisors of $R$. Restrict to the line. Because $R_0$ is squarefree, compute

$$
\bigl(A_0/G_0\bigr)(R_0')^{-1}\bmod R_0
$$

and take its remainders modulo all $P_i(0,Y)$. These are the nonzero prime field elements represented by $j_i$. Their least positive representatives are read directly in the single power basis of the work field. The univariate operations cost $\widetilde O(\ell h)$ bits by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic) using one remainder tree.

The extracted powers have degree sum at most $h$. Use binary powering and a balanced product tree. At each level the sum of the degree budgets is at most $h$, so [grid](1_tables.md#6_multivariate/1_tables::lem::grid) and [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes) give the bound. Divide by their product using [series](1_tables.md#6_multivariate/1_tables::lem::series). Over a perfect field the quotient is a $p$-th power exactly when every exponent of every nonzero monomial is divisible by $p$, which is checked directly on the supported indices. Equivalently all remaining factor multiplicities are divisible by $p$. The test therefore detects every missing factor of multiplicity prime to $p$. $\blacksquare$
