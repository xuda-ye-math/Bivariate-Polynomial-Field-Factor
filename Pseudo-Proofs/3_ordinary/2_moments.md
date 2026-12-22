---
namespace: 3_ordinary/2_moments
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/4_lifting.md
---

# Linear tests on the local factors

Let $L=\mathbb F_q$ have characteristic $p$. Use a monic $S\in L[T,Y]$ of total and $Y$ degree $d\ge1$ at a regular fiber as in [fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber). Here $d$ denotes the current degree, which can be smaller than the degree of the chosen point. We assume $q>(d+2)^{100}$.

---

<a id="3_ordinary/2_moments::def::labels"></a>`def::labels` << [1_arithmetic/4_lifting::def::fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber)

**Definition (Ordinary labels).**
Take $a=1+\lceil16d/e\rceil$, $C=P^a$, $m_C=ae$ and $B=L[T]/C$. Use the lifts from [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift). A vector $v\in\mathbb F_p^s$ is true if its entries are constant on the indices belonging to each irreducible factor of $S$ over $L$. Put

$$
                 R_v=\sum_i v_i(S/J_i)(J_i)_Y\quad\text{in }B[Y]
$$

and take the representative of $T$ degree below $m_C$. For $Q\in B[Y]$ of $Y$ degree below $d$, use the moments

$$
      \pi_j(Q,v)=[T^{-1-j}]\,\frac{[Y^{d-1}]\,(Q R_v)}{C},
                  \qquad j\ge0 .
$$

The expansion is at infinity. Reduction of the numerator modulo $C$ preserves every moment.

---

<a id="3_ordinary/2_moments::lem::columns"></a>`lem::columns` << [def::labels](#3_ordinary/2_moments::def::labels), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (One column per local factor).**
For $j$ in an initial interval of length at most $6s$, the matrix of these moments in $v$ costs $\widetilde O(m_C d\log q)$ bits to form from $Q$ and the lifts. For true $v$ the polynomial $R_v$ has total degree below $d$. At any simple branch through the fiber belonging to $J_i$ one has

$$
                R_v(T,\phi(T))\equiv v_i S_Y(T,\phi(T))
                        \pmod{(T-\alpha)^a}
$$

for every $v$, where $P(\alpha)=0$ and the local index is transported by the embedding $T\bmod P\mapsto\alpha$.

**Proof.**
Form $[QS/Y^d]_{\ge0}$, the polynomial part in $Y$, then all its local traces by [trace](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::trace). For each trace, divide by $C$ at infinity by reversed series inversion from [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic). These are the required columns by the trace identity. The cost includes $s$ divisions to length $O(m_C)$, with $s\le d$.

For any true group with product $H$, uniqueness in [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift) identifies its contribution for the group indicator with $(S/H)H_Y\bmod C$. Its total degree is less than $d<m_C$. At a simple branch, all terms outside its own local index contain the vanishing factor. Differentiating the product gives the indicated congruence. $\blacksquare$

---

<a id="3_ordinary/2_moments::def::first"></a>`def::first` << [def::labels](#3_ordinary/2_moments::def::labels)

**Definition (First test).**
Draw $Q$ uniformly with $\deg_Y Q<d$ and $\deg_T Q<m_C-d-s$. Impose the $s$ equations $\pi_j(Q,v)=0$ for $0\le j<s$.

---

<a id="3_ordinary/2_moments::lem::denominator"></a>`lem::denominator` << [def::first](#3_ordinary/2_moments::def::first)

**Lemma (A short row relation).**
Every true vector passes the first test. For a fixed $v$, either the map from $Q$ to the $s$ moments has full rank over $L$, or there are polynomials $\Delta\in L[T]$ and $W\in L[T,Y]$ with

$$
  0\ne\Delta,\quad \ell=\deg\Delta<s,\quad
  \deg_T W<d+s,\quad \deg_Y W<d,\qquad
                   \Delta R_v\equiv W\pmod C .
$$

In the full rank case the probability of passing is $q^{-s}$.

**Proof.**
For a true vector the $T$ degree of $QR_v$ is at most $m_C-s-2$ by [columns](#3_ordinary/2_moments::lem::columns). All tested coefficients vanish. Otherwise, if the rank is deficient, take the coefficients of a nonzero row relation as those of $\Delta$ in ascending order. Thus the coefficient of $T^{-1}$ in $([Y^{d-1}]\,(Q\Delta R_v))/C$ vanishes for every allowed $Q$.

Let $W$ be the remainder of $\Delta R_v$ modulo $C$. Test the relation on $Q=T^iY^{d-1-k}$ for $0\le k<d$ and $0\le i<m_C-d-s$. The first $m_C-d-s$ negative coefficients of $([Y^k]W)/C$ vanish. If the numerator is nonzero of degree $u$, the leading exponent is $u-m_C$. Thus $u<d+s$. Finally a surjective linear map of finite vector spaces takes the uniform distribution to the uniform distribution. $\blacksquare$

---

<a id="3_ordinary/2_moments::rem::rank"></a>`rem::rank` << [def::first](#3_ordinary/2_moments::def::first)

**Remark (Ranks zero and one).**
Over $L=\mathbb F_{17^{128}}$ take $P=T$, $d=s=17$, $C=T^{273}$ and

$$
    S=Y^{17}-B_0^{16}(Y+T), \qquad B_0=1\ \text{or}\ 1-T .
$$

Both polynomials are irreducible. After division by $B_0^{17}$ the equation is $u^{17}-u=T/B_0$ with $u=Y/B_0$. The right side has a simple pole, whereas every pole on the left for $u\in L(T)$ has order divisible by $17$. Adjoining one root supplies all roots by translations in $\mathbb F_{17}$. The Galois group is a nontrivial subgroup of this group of prime order. The monic polynomial is therefore irreducible over $L(T)$ and over $L[T]$.

At $T=0$ label the roots $i$ by $v_i=i$. This vector is false. The lifts have roots $B_0(i-T/B_0-(T/B_0)^{17})$ modulo $C$ since $17^2>273$. By [columns](#3_ordinary/2_moments::lem::columns) and interpolation at the lifted roots,

$$
        B_0 R_v\equiv-B_0^{16}(Y+T)-T^{17}\pmod C .
$$

For $B_0=1$ this makes the numerator of every first test have $T$ degree at most $m_C-s-1$. The rank is zero. For $B_0=1-T$ the same degree estimate gives $\pi_j(Q,v)-\pi_{j+1}(Q,v)=0$ for $0\le j<s-1$ by taking the moments of $(1-T)R_v$. The constant coefficient in $Y$ of $R_v$ has coefficient $-1$ at $T^{272}$, from $-T^{17}/(1-T)$. Thus $Q=Y^{16}$ gives a nonzero first moment and the rank is one.

---

<a id="3_ordinary/2_moments::lem::tangent"></a>`lem::tangent` << [def::first](#3_ordinary/2_moments::def::first)

**Lemma (Large characteristic).**
If $p>3d^2$, every vector for which the first map has deficient rank is true.

**Proof.**
Take $\Delta,W$ from [denominator](#3_ordinary/2_moments::lem::denominator) and put

$$
 V=\Delta S_Y,\qquad
 \mathcal D=S_Y\partial_T-S_T\partial_Y,\qquad
 A=V\mathcal DW-W\mathcal DV .
$$

We have $\deg W\le 2d+s-2$, $\deg V\le2d-2$ and $\deg A<6d$. On every simple branch through a root $\alpha$ of $P$, the operator $\mathcal D$ acts by $S_Y$ times differentiation in $T$. By [columns](#3_ordinary/2_moments::lem::columns), $W-v_iV$ has order at least $a$ there. Replacing $W$ by this difference leaves $A$ unchanged. Hence $A$ has order at least $a-1$ on the branch.

Divide $A$ by $S$ in $Y$. At every $\alpha$ the $d$ branches are distinct modulo $T-\alpha$. Their Vandermonde determinant is a unit, so all coefficients of the remainder vanish modulo $(T-\alpha)^{a-1}$. The remainder is divisible by $P^{a-1}$ and has total degree below $6d$ by monic division. Since $e(a-1)\ge16d$, it vanishes.

On each branch $W/V$ therefore has derivative zero. It is regular with value $v_i$, since $\operatorname{ord}_\alpha V=\operatorname{ord}_P\Delta\le(s-1)/e<a$. Every nonconstant exponent in its series is a multiple of $p$. It follows that $W-v_iV$ has order at least $p$ there.

If the global irreducible $H$ containing the branch did not divide this difference, its resultant with the difference would be nonzero of degree at most $3d^2$ by [contact](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::contact). Its root product at $\alpha$ has order at least $p$, a contradiction. Thus $W/V=v_i$ on $H$, forcing the same label at every index of $H$. $\blacksquare$
