---
namespace: 4_geometric/3_rank
imports:
  - 1_labels.md
  - 2_projection.md
---

# Rank on the quotient by geometric labels

Use the labels<sup>[labels](1_labels.md#4_geometric/1_labels::def::labels)</sup> and the two systems $\Pi_Q$<sup>[projection](2_projection.md#4_geometric/2_projection::def::projection)</sup> and $A_1F-A^{[q]}$<sup>[evaluation](2_projection.md#4_geometric/2_projection::def::evaluation)</sup>. Both descend to the quotient by $U_\Omega$<sup>[preservation](2_projection.md#4_geometric/2_projection::lem::preservation)</sup>. We analyze one direction in an eigenspace of this quotient at a time.

---

<a id="4_geometric/3_rank::def::direction"></a>`def::direction` << [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/1_labels::def::numerator](1_labels.md#4_geometric/1_labels::def::numerator)

**Definition (A direction with a denominator).**
Fix $v\in W_\Omega$ representing a nonzero eigenvector in the quotient. Suppose we have

$$
v\notin U_\Omega,\qquad Fv=\zeta v+w,\qquad w\in U_\Omega,
$$

and polynomials $\Delta\in\Omega[T]$, $N\in\Omega[T,Y]$ satisfying

$$
\Delta R_v\equiv N\pmod C,\qquad 0\le\ell=\deg\Delta<s,\qquad
\deg_T N<d+s,\qquad \deg_Y N<d.
$$

Write $N_F=\zeta N+\Delta R_w$. By [branches](1_labels.md#4_geometric/1_labels::lem::branches), $N_F$ has the same degree bounds as $N$. Linearity and inverse Frobenius on external coefficients give

$$
\Delta R_{Fv}\equiv N_F\pmod C,\qquad
\Delta^- R_{v^-}\equiv N^-\pmod C .
$$

---

<a id="4_geometric/3_rank::lem::obstruction"></a>`lem::obstruction` << [def::direction](#4_geometric/3_rank::def::direction), [4_geometric/1_labels::def::numerator](1_labels.md#4_geometric/1_labels::def::numerator)

**Lemma (A nonzero remainder).**
For every direction with a denominator, the following remainder in $Y$ is nonzero and has total degree less than $6qd$.

$$
\bigl((\Delta^-)^q S_Y^{q-1}N_F-\Delta(N^-)^q\bigr)\bmod S.
$$

All $q$-th powers in this expression are polynomial powers, including powers of the variables.

**Proof.**

1. **From an identity to constant values.**
   Since $S$ has a squarefree fiber, $S_Y$ is invertible in $\Omega(T)[Y]/S$. In this algebra set

   $$
   \rho=\frac{N}{\Delta S_Y},\qquad
   \rho_F=\frac{N_F}{\Delta S_Y},\qquad
   \rho^-=\frac{N^-}{\Delta^- S_Y}.
   $$

   A zero remainder would imply $\rho_F=(\rho^-)^q$. Suppose $\rho^-$ is nonconstant on an absolute factor $G$. Then $\rho_F$ is nonconstant there as well. Choose a value $\tau\in\Omega$ with $S(\tau,Y)$ squarefree and $\Delta(\tau)\Delta^-(\tau)\ne0$. Only finitely many values are excluded by the resultant with $S_Y$ and these two polynomials. Choose a root of $G(\tau,Y)$ and let $c$ be the value of $\rho^-$ at this point.

   The polynomial $N_F-c^q\Delta S_Y$ has total degree less than $3d$ and is not divisible by $G$. On the selected formal branch it equals $\Delta S_Y(\rho^--c)^q$, so it vanishes to order at least $q$ in $T-\tau$. Its resultant with the monic $G$ is nonzero and divisible by $(T-\tau)^q$, since the resultant is the product over all the series roots of $G$ at $\tau$. All the other factors in the product are regular. The Sylvester determinant bounds its $T$-degree by

   $$
   (\deg_Y G)\,3d+(\deg_T G)\,3d\le6d^2<q.
   $$

   This contradiction makes $\rho^-$ constant on every component. The coefficient automorphism taking $q$-th powers and fixing the variables permutes these components and sends $\rho^-$ to $\rho$. Write $c_G$ for the resulting constant value of $\rho$ on $G$.

2. **Propagation around the fiber.**
   Call a root $\alpha$ of $P$ good if $\operatorname{ord}_\alpha\Delta<a$. At a point $x$ above such a root on $G$, substitute its branch into $N-c_G\Delta S_Y$, which vanishes identically there. The congruence for $N$ and [branches](1_labels.md#4_geometric/1_labels::lem::branches) give

   $$
   \Delta(T)S_Y(T,\phi_x)\bigl(v(x)-c_G\bigr)
      \equiv0\pmod{(T-\alpha)^a}.
   $$

   The derivative is a unit, so $v(x)=c_G$. There are at most $\ell/a<s/a\le e/16$ roots that are not good. Hence the Frobenius cycle has two adjacent good roots, allowing the same root twice if $e=1$.

   Every component meets the fiber over the first of these roots. By [extension](1_labels.md#4_geometric/1_labels::lem::extension), evaluation of $Fv=\zeta v+w$ at such points gives

   $$
   c_{\gamma G}=\zeta c_G+w_G
   $$

   for all $G$, where $w_G$ is the constant value of $w$ on $G$. If the values agree with $c_G$ above any one root, the same relation for $v(\gamma x)$ gives agreement above the next root. This propagates to all roots and forces $v\in U_\Omega$, a contradiction.

3. **Degree.**
   Each of $N,N_F$ has total degree less than $3d$, and $\deg\Delta<d$. The two terms before reduction have degrees less than $(2q+2)d$ and $(3q+1)d$, respectively. Monic reduction replaces $Y^d$ by terms of total degree at most $d$. It cannot increase total degree. $\blacksquare$

---

<a id="4_geometric/3_rank::lem::elimination"></a>`lem::elimination` << [def::direction](#4_geometric/3_rank::def::direction), [4_geometric/2_projection::def::evaluation](2_projection.md#4_geometric/2_projection::def::evaluation)

**Lemma (Eliminating the unknown denominator).**
Fix the direction and the distinct regular points $z_j$. If $(A_1F-A^{[q]})v=0$, the vector with entries

$$
(\Delta^-(z_j))^q\nu_j\bigl(N_F(z_j,Y)\bigr)
 -\Delta(z_j)\mu_j\bigl(N^-(z_j,Y)\bigr)^q
$$

lies in a subspace of dimension at most $2\ell$ independent of the $b_j$. Except for at most $6qd$ possible values of $z_j$, the entry is the trace pairing of $b_j^q$ with a nonzero element of the fiber algebra after extension to $\Omega$.

**Proof.**

1. **Dimension of the error space.**
   Let $\mathcal E$ be the kernel of the Vandermonde matrix with rows $(z_j^k)_j$ for $0\le k<m-\ell$. It has dimension $\ell$. Abbreviate the vectors $(\Delta(z_j))_j$ and $((\Delta^-(z_j))^q)_j$ by $u$ and $u'$ respectively. Apply [moments](2_projection.md#4_geometric/2_projection::lem::moments) to $Fv$ and $v^-$. Raise the second resulting vector relation to the $q$-th power. Since $(Av^-)^{[q]}=A^{[q]}v$, the results are

   $$
   \begin{aligned}
   \operatorname{diag}(u) A_1Fv
       -\bigl(\nu_j(N_F(z_j,Y))\bigr)_j &\in\mathcal E,\\
   \operatorname{diag}(u') A^{[q]}v
       -\bigl(\mu_j(N^-(z_j,Y))^q\bigr)_j &\in\mathcal E^{[q]} .
   \end{aligned}
   $$

   Cross multiplication and subtraction place the stated vector in

   $$
   \operatorname{diag}(u')\mathcal E+
   \operatorname{diag}(u)\mathcal E^{[q]}.
   $$

   Here $\mathcal E^{[q]}$ is the image of $\mathcal E$ under coordinatewise Frobenius. This map preserves dimension, and both summands are fixed before choosing the $b_j$. This calculation also applies when some of the diagonal entries are zero.

2. **Trace coefficient.**
   Trace commutes with $q$-th powers. Thus the entry pairs $b_j^q$ with the remainder from [obstruction](#4_geometric/3_rank::lem::obstruction) specialized at $z_j$ and divided by $S_Y(z_j,Y)^q$. The divisor is a unit. At least one coefficient of the remainder in $Y$ is a nonzero polynomial in $T$ of degree less than $6qd$. Away from its roots the specialization is nonzero because the remainder has $Y$-degree below $d$. $\blacksquare$

---

<a id="4_geometric/3_rank::lem::minor"></a>`lem::minor` << [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/2_projection::def::projection](2_projection.md#4_geometric/2_projection::def::projection), [4_geometric/2_projection::def::evaluation](2_projection.md#4_geometric/2_projection::def::evaluation)

**Lemma (Existence of a full minor).**
Fix a nonzero eigenspace of $F$ on $W_\Omega/U_\Omega$ of dimension $c$. Choose representatives of a basis in $W_\Omega$. Restrict the stacked matrices $\Pi_Q$ and $A_1F-A^{[q]}$ to these $c$ columns. At least one $c$ by $c$ minor is a nonzero rational function of the coefficients of $Q$, the points $z_j$, and the coefficients of the $b_j$ in the power bases $1,Y,\ldots,Y^{d-1}$.

**Proof.**

1. **Parameters in a larger field.**
   The entries are rational functions. Interpolation and Vandermonde inversion give such functions, and for the traces the inverse of the derivative exists on the squarefree fibers. Take arbitrarily large finite extensions of $H$ containing the basis coordinates and the eigenvalue. Denote the size of such a field by $Q_0$. Draw the parameters there as in the two systems, keeping the exponent $q$ fixed.

   The probability that the points pass the distinctness and squarefreeness checks is at least

   $$
   1-\frac{\binom m2+2md^2}{Q_0}>\frac12 .
   $$

   Indeed $\operatorname{Res}_Y(S,S_Y)$ is nonzero by the original fiber, and has $T$-degree at most $2d^2$ by the Sylvester determinant. The bound holds already for $Q_0=q^4$.

2. **One projective direction.**
   Fix a nonzero linear combination $v$ of the chosen representatives over this finite field. Its class in the quotient is nonzero. When $Q\mapsto\Pi_Q v$ is surjective over $\Omega$, it has the same rank over the sampling field. The probability that $v$ satisfies the first system is then $Q_0^{-s}$.

   Otherwise [denominator](2_projection.md#4_geometric/2_projection::lem::denominator) gives a pair $\Delta,N$ over the sampling field. Fix the pair using only $v$. We are in the setting of [direction](#4_geometric/3_rank::def::direction). For points passing the checks, let $b$ count those among them in the exceptional set of [elimination](#4_geometric/3_rank::lem::elimination).

   Given the points, each of the other $m-b$ coordinates of the vector in that lemma is uniform in the sampling field, independently of all the others. In fact each squarefree fiber algebra is a product of finite fields, so raising to $q$ is bijective. Its trace pairing is nondegenerate because after extension to $\Omega$ it is a sum of coordinate products. The nonzero trace coefficients belong to the fiber algebras over the sampling field, which is closed under inverse Frobenius as well.

   The two Vandermonde kernels and diagonal maps defining the prescribed subspace are defined over that field. It has at most $Q_0^{2\ell}$ points there. Projecting to the $m-b$ uniform coordinates bounds the conditional probability of satisfying the second system by $Q_0^{2\ell-m+b}$. Before conditioning the point draws, count exceptional values among all draws, including any repeated ones. Independence gives

   $$
   \mathbb E Q_0^b
       \le \bigl(1+(Q_0-1)6qd/Q_0\bigr)^m
       \le (1+6qd)^m .
   $$

   Conditioning on passing the point checks costs a factor at most two. In this case the probability that $v$ survives is at most $2(1+6qd)^m Q_0^{2\ell-m}$.

3. **All directions.**
   There are $(Q_0^c-1)/(Q_0-1)$ projective directions. Rank loss over $\Omega$ is equivalent to rank loss over the sampling field since the restricted matrix has entries there. Since $c\le s$ by [extension](1_labels.md#4_geometric/1_labels::lem::extension), the probability of rank loss is bounded by

   $$
   \frac{Q_0^c-1}{Q_0-1}
      \bigl(Q_0^{-s}+2(1+6qd)^m Q_0^{2(s-1)-m}\bigr).
   $$

   With $m=6s$ this tends to zero as $Q_0$ grows. Hence there exists a full rank specialization, proving the assertion about rational functions. $\blacksquare$

---

<a id="4_geometric/3_rank::lem::rank"></a>`lem::rank` << [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/2_projection::def::tables](2_projection.md#4_geometric/2_projection::def::tables), [4_geometric/2_projection::def::projection](2_projection.md#4_geometric/2_projection::def::projection), [4_geometric/2_projection::def::evaluation](2_projection.md#4_geometric/2_projection::def::evaluation)

**Lemma (Rank over the sampling field).**
Use $H=\mathbb F_{q^4}$ for all draws. Except with probability $O(d^4/q^3)$, the stacked matrices $\Pi_Q$ and $A_1F-A^{[q]}$ are injective on each eigenspace of $F$ on $W_\Omega/U_\Omega$.

**Proof.**

1. **Degrees of the functionals.**
   Treat $z_j$ and the $d$ coefficients of $b_j(Y)$ as independent variables, with $\deg_Y b_j<d$. For each fixed regular point and $0\le i<d$, simple partial fractions give

   $$
   \mu_j(Y^i)=[Y^{-1}]\,\frac{b_j(Y)Y^i}{S(z_j,Y)},\qquad
   \nu_j(Y^i)=[Y^{-1}]\,\frac{b_j(Y)^qY^i}{S(z_j,Y)}.
   $$

   Indeed the sum of the simple residues is the trace formula, and the polynomial part contributes nothing. Thus the unreduced $q$-th power may be used for the degree bound.

   Write $S(z,Y)=Y^d+\sum_{h=1}^d s_h(z)Y^{d-h}$. Each $\deg s_h\le h$ by the total degree bound. In the series $Y^d/S(z,Y)$ the coefficient of $Y^{-h}$ has degree at most $h$ in $z$, by comparing coefficients after multiplication by $Y^{-d}S(z,Y)$.

   For the second numerator the largest relative index needed is $q(d-1)+i+1-d\le q(d-1)$. Including degree $q$ in the coefficients of $b_j$, the total parameter degree is at most $qd$. The first numerator gives the bound $d$.

2. **Interpolation and the inverse matrix.**
   The formula for $I_\xi$ adds at most $m-1$ to the degree, since each $Z(T)/(T-z_j)$ is a product of $m-1$ linear factors. Division of $CI_\xi$ by the monic $Z$ to form $Q_\xi$ adds at most $m_C$.

   Indeed the coefficient of $T^{m-h}$ in $Z$ is homogeneous of degree $h$ in the points. At depth $k$ below the leading possible degree, each step of long division multiplies an earlier coefficient at depth $k-h$ by a coefficient of degree $h$. The increase is at most $k$ by induction, and the quotient has degree at most $m_C-1$.

   Taking the negative coefficients is a fixed linear operation. To recover row $j$ from the moments, combine them with the coefficients in increasing order of

   $$
   \frac{Z(T)}{(T-z_j)Z'(z_j)}.
   $$

   This polynomial has value one at $z_j$ and zero at the other nodes. Thus for $\Lambda=\prod_j Z'(z_j)$ the matrices $\Lambda A$ and $\Lambda A_1$ have polynomial entries of total parameter degrees $O(d^2)$ and $O(qd+d^2)$, respectively. We used $m=6s\le6d$ and $m_C\le32d$.

3. **Specialization.**
   Multiply the second system by $\Lambda^q$. Its coefficients now have degrees $O(qd^2)$, since the two terms are $\Lambda^{q-1}(\Lambda A_1)F$ and $(\Lambda A)^{[q]}$. The first system is linear in its parameters. For the representatives of a fixed eigenspace, [minor](#4_geometric/3_rank::lem::minor) therefore supplies a nonzero polynomial minor of degree $O(cqd^2)=O(qd^3)$. Clearing denominators keeps the minor nonzero as a polynomial and preserves rank at distinct nodes.

   A nonzero polynomial over $\Omega$ of total degree $u$ vanishes on independent uniform inputs in $H$ with probability at most $u/|H|$. To see this, take degree $j$ in the last variable. The leading coefficient vanishes with probability at most $(u-j)/|H|$ by induction. Otherwise the univariate root bound adds at most $j/|H|$.

   The probability that this minor vanishes is thus $O(d^3/q^3)$, including the factor of at most two for conditioning on the point checks as in [minor](#4_geometric/3_rank::lem::minor). By [extension](1_labels.md#4_geometric/1_labels::lem::extension) there are at most $t\le d$ eigenvalues. A union bound gives the result. $\blacksquare$
