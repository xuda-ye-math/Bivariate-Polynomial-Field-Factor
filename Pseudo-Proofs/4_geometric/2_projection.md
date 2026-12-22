---
namespace: 4_geometric/2_projection
imports:
  - 1_labels.md
---

# Two systems of linear equations

Use the closed fiber and its labels<sup>[labels](1_labels.md#4_geometric/1_labels::def::labels)</sup> and the polynomial $R_v$<sup>[numerator](1_labels.md#4_geometric/1_labels::def::numerator)</sup>. All negative powers of $T$ or $Y$ are read at infinity. Coefficient extraction in $Y$ from a polynomial product always precedes any reduction modulo $S$.

---

<a id="4_geometric/2_projection::def::tables"></a>`def::tables` << [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/1_labels::def::numerator](1_labels.md#4_geometric/1_labels::def::numerator)

**Definition (Trace table).**
Set $H=\mathbb F_{q^4}\subset\Omega$ and $m=6s$. Use a normal basis of $L_t/L$ in each position of $W$. For $Q\in (H[T]/C)[Y]$ with $\deg_Y Q<d$, its trace table has entries

$$
[T^{-1-k}]\,\frac{\widehat b\,\operatorname{Tr}_{(B[Y]/J_i)/B}(Q)}{C},
\qquad 1\le i\le s,\quad b\ \text{a basis element},\quad 0\le k<m.
$$

The trace of multiplication extends by scalars from $L$ to $H$, so its value on $Q$ belongs to $H[T]/C$. Products in the numerator are taken modulo $C$. Changing representatives adds only a polynomial to the fraction. No restriction on the intersection of $E$ and $H$ is imposed.

---

<a id="4_geometric/2_projection::lem::columns"></a>`lem::columns` << [4_geometric/1_labels::def::numerator](1_labels.md#4_geometric/1_labels::def::numerator), [def::tables](#4_geometric/2_projection::def::tables)

**Lemma (Computing columns from a trace table).**
For a polynomial $Q$ over $H$ modulo $C$ of $Y$-degree less than $d$, set

$$
Q^\ast=\bigl[QS/Y^d\bigr]_{\deg_Y\ge0}\pmod C.
$$

The trace table for $Q^\ast$ is the matrix, in the chosen basis, of the map

$$
v\longmapsto \biggl([T^{-1-k}]\,\frac{[Y^{d-1}]\,(Q R_v)}{C}\biggr)_{0\le k<m}.
$$

**Proof.**

Work at a root $\alpha$ of $P$ modulo $(T-\alpha)^a$, after extending coefficients to $\Omega$. For every branch $\phi$ above $\alpha$, expansion of $1/(Y-\phi)$ at infinity gives

$$
[Y^{d-1}]\,\frac{QS}{Y-\phi}
=\sum_{j\ge0}[Y^{d+j}]\,(QS)\,\phi^j=Q^\ast(T,\phi).
$$

The lifted linear factors in each $J_i$ have pairwise unit differences. The trace is therefore the sum of these evaluations over the branches of $J_i$. The expansion in [branches](1_labels.md#4_geometric/1_labels::lem::branches) gives the desired identity on each basis column at every $\alpha$. The Chinese remainder theorem gives it modulo $C$, and taking the negative coefficients proves the formula. $\blacksquare$

---

<a id="4_geometric/2_projection::def::projection"></a>`def::projection` << [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/1_labels::def::numerator](1_labels.md#4_geometric/1_labels::def::numerator), [def::tables](#4_geometric/2_projection::def::tables)

**Definition (First projection).**
Choose the coefficients of $Q$ independently and uniformly in $H$ in the range

$$
\deg_T Q<h=m_C-d-s,\qquad \deg_Y Q<d.
$$

The first equations are $\Pi_Q v=0$, where

$$
(\Pi_Q v)_k=[T^{-1-k}]\,\frac{[Y^{d-1}]\,(Q R_v)}{C},
\qquad 0\le k<s.
$$

---

<a id="4_geometric/2_projection::lem::denominator"></a>`lem::denominator` << [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/1_labels::def::numerator](1_labels.md#4_geometric/1_labels::def::numerator), [def::projection](#4_geometric/2_projection::def::projection)

**Lemma (A denominator from a row relation).**
The first projection annihilates $U_\Omega$ for every choice of its parameters. For fixed $v\in W_\Omega$, let the coefficients of $Q$ range over $\Omega$. If the map $Q\mapsto\Pi_Q v$ is not onto $\Omega^s$, there are polynomials $\Delta\in\Omega[T]$ and $N\in\Omega[T,Y]$ with

$$
\Delta R_v\equiv N\pmod C,\qquad
0\le\ell=\deg\Delta<s,\qquad
\deg_T N<d+s,\qquad \deg_Y N<d.
$$

These polynomials can be taken over any field containing $L$ and the coordinates of $v$.

**Proof.**

1. **Vanishing.**
   For $v\in U_\Omega$, [branches](1_labels.md#4_geometric/1_labels::lem::branches) gives $\deg_T R_v<d$. Hence $\deg_T(QR_v)\le h+d-2<m_C-s$. Division by $C$ leaves the first $s$ negative coefficients zero.

2. **A row relation.**
   Choose a nonzero dependence between the $s$ outputs as linear forms on the coefficients of $Q$. Write its coefficients in increasing order as the coefficients of $\Delta$. Ordinary linear elimination works over the specified field of definition. Multiplication by $T^k$ moves the coefficient of $T^{-1-k}$ to that of $T^{-1}$. Test the dependence on $Q=T^bY^{d-1-j}$ to obtain

   $$
   [T^{-1-b}]\,\frac{[Y^j]\,(\Delta R_v)}{C}=0
   \qquad(0\le b<h,\ 0\le j<d).
   $$

   Take $N$ to be the remainder of $\Delta R_v$ modulo $C$. A nonzero remainder coefficient of $T$-degree $u<m_C$ has leading exponent $u-m_C$ after division by $C$. Therefore $u<m_C-h=d+s$ for each $Y$ coefficient. $\blacksquare$

---

<a id="4_geometric/2_projection::def::evaluation"></a>`def::evaluation` << [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/1_labels::def::numerator](1_labels.md#4_geometric/1_labels::def::numerator), [def::tables](#4_geometric/2_projection::def::tables)

**Definition (Second system).**
Independently of the first projection, choose $m$ points $z_j$ uniformly and independently in $H$, conditioned on distinctness and squarefreeness of every $S(z_j,Y)$. Choose independent uniform $b_j$ in the respective algebras $H[Y]/S(z_j,Y)$. For polynomials $f$ of degree less than $d$, let

$$
\mu_j(f)=\operatorname{Tr}\biggl(\frac{b_j f}{S_Y(z_j,Y)}\biggr),
\qquad
\nu_j(f)=\operatorname{Tr}\biggl(\frac{b_j^q f}{S_Y(z_j,Y)}\biggr),
$$

using the trace to $H$. The power of $b_j$ is taken in the algebra. Extend both functionals linearly to $\Omega$.

For either family $\xi=\mu,\nu$, put

$$
Z(T)=\prod_{j=1}^m(T-z_j),\qquad
I_\xi(T,Y)=\sum_{j=1}^m\frac{Z(T)}{T-z_j}
  \sum_{i=0}^{d-1}\xi_j(Y^i)Y^{d-1-i},\qquad
Q_\xi=\bigl[CI_\xi/Z\bigr]_{\deg_T\ge0}.
$$

Thus $[Y^{d-1}]\,(I_\xi(z_j,Y)f)=Z'(z_j)\xi_j(f)$. Define $A_\xi$ by the invertible Vandermonde system

$$
\sum_{j=1}^m z_j^k (A_\xi v)_j
=[T^{-1-k}]\,\frac{[Y^{d-1}]\,(Q_\xi R_v)}{C},
\qquad 0\le k<m.
$$

Write $A=A_\mu$ and $A_1=A_\nu$. With $[q]$ denoting entrywise $q$-th powers of a matrix or vector, the second equations are

$$
(A_1F-A^{[q]})v=0.
$$

The entries act on the $L$-coordinates of $v$ in the chosen normal bases. We extend the matrix linearly to $\Omega$. Both systems are also defined over any finite extension of $H$ by taking all random parameters in that extension, taking the fiber traces to that extension, and keeping $q$ fixed.

---

<a id="4_geometric/2_projection::lem::moments"></a>`lem::moments` << [4_geometric/1_labels::def::numerator](1_labels.md#4_geometric/1_labels::def::numerator), [def::evaluation](#4_geometric/2_projection::def::evaluation)

**Lemma (Moments after multiplication by a denominator).**
Suppose $v\in W_\Omega$ and

$$
\Delta R_v\equiv N\pmod C,\qquad
0\le\ell=\deg\Delta<s,\qquad
\deg_T N<d+s,\qquad \deg_Y N<d
$$

with $\Delta\in\Omega[T]$. For either family of functionals and $0\le k<m-\ell$,

$$
\sum_{j=1}^m z_j^k\Delta(z_j)(A_\xi v)_j
 = \sum_{j=1}^m z_j^k \xi_j\bigl(N(z_j,Y)\bigr).
$$

**Proof.**

Take the linear combination of rows $k,\ldots,k+\ell$ with the coefficients of $\Delta$ in increasing order. The last row index is less than $m$. The formula for $A_\xi$ and the congruence give the left side as

$$
[T^{-1}]\,\frac{[Y^{d-1}]\,(T^k Q_\xi N)}{C}.
$$

Since $CI_\xi-ZQ_\xi$ has $T$-degree less than $m$, every term of $I_\xi/Z-Q_\xi/C$ has exponent at most $-m_C-1$. Since $\deg_T(T^kN)<d+7s<m_C$, we may replace $Q_\xi/C$ by $I_\xi/Z$. The coefficient of $T^{-1}$ in a polynomial divided by $Z$ is the sum of the numerators in its simple partial fractions. The term at $z_j$ is

$$
z_j^k\,\frac{[Y^{d-1}]\,(I_\xi(z_j,Y)N(z_j,Y))}{Z'(z_j)}
= z_j^k \xi_j\bigl(N(z_j,Y)\bigr).
$$

Summation gives the identity, including when some $\Delta(z_j)$ vanish. $\blacksquare$

---

<a id="4_geometric/2_projection::lem::preservation"></a>`lem::preservation` << [4_geometric/1_labels::def::labels](1_labels.md#4_geometric/1_labels::def::labels), [4_geometric/1_labels::def::numerator](1_labels.md#4_geometric/1_labels::def::numerator), [def::projection](#4_geometric/2_projection::def::projection), [def::evaluation](#4_geometric/2_projection::def::evaluation)

**Lemma (Preservation of geometric labels).**
Both systems annihilate $U_\Omega$ for every allowed choice of parameters.

**Proof.**

The first system annihilates $U_\Omega$ by [denominator](#4_geometric/2_projection::lem::denominator). For $v\in U$, apply [moments](#4_geometric/2_projection::lem::moments) with $\Delta=1$ and $N=R_v$. By [branches](1_labels.md#4_geometric/1_labels::lem::branches) and Vandermonde invertibility,

$$
(Av)_j=\mu_j\bigl(R_v(z_j,Y)\bigr),\qquad
(A_1Fv)_j=\nu_j\bigl(R_{Fv}(z_j,Y)\bigr).
$$

In the squarefree algebra at $z_j$ the ratio $R_{Fv}/S_Y$ equals $(R_v/S_Y)^q$ because the equality holds at every root. Trace commutes with $q$-th powers, as seen by summing over these roots. Thus $A_1Fv=(Av)^{[q]}=A^{[q]}v$, where the last equality uses the $L$-coordinates of $v$. The matrix equality on $U$ extends linearly to $U_\Omega$. $\blacksquare$
