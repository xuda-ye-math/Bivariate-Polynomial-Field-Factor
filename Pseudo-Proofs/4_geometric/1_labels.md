---
namespace: 4_geometric/1_labels
imports: []
---

# Labels on a closed fiber

Fix an algebraic closure $\Omega$ of a finite field $L=\mathbb F_q$. A geometric branch through a simple root of a fiber is specified by its initial point. We use all conjugates of the fiber when comparing labels.

---

<a id="4_geometric/1_labels::def::labels"></a>`def::labels`

**Definition (Local and geometric labels).**
Let $S\in L[T,Y]$ be irreducible, monic in $Y$, with

$$
\deg S=\deg_Y S=d\ge 1,\qquad q>(d+2)^{40}.
$$

Write $r$ for the number of absolute factors of $S$, each normalized to be monic in $Y$. Let $P\in L[T]$ be monic irreducible of degree $1\le e\le16d$. Assume that the reduction of $S$ over $E=L[T]/P$ is squarefree. Put

$$
a=\lceil 16d/e\rceil,\qquad C=P^a,\qquad m_C=ae,\qquad B=L[T]/C.
$$

Write $J_1,\ldots,J_s\in B[Y]$ for the monic factors of $S\bmod C$ lifting the distinct monic irreducible factors over $E$. Put $n_i=\deg_Y J_i$. Thus $\sum_i n_i=d$ and $16d\le m_C\le32d$.

Fix a positive divisor $t$ of $e$ with $t\le d$. Let $L_t$ be the degree $t$ subfield of $E$ over $L$. Set

$$
W=L_t^s,\qquad F(v_1,\ldots,v_s)=(v_1^q,\ldots,v_s^q),\qquad \dim_L W=st.
$$

For each root $\alpha$ of $P$, write $\iota_\alpha:E\to\Omega$ for the embedding sending $T\bmod P$ to $\alpha$. At a point $x=(\alpha,\beta)$ with $S(\alpha,\beta)=0$, there is a unique $i$ for which $J_i(\alpha,\beta)=0$. The value of $v\in W$ at this point is

$$
v(x)=\iota_\alpha(v_i).
$$

Let $U\subseteq W$ consist of the labels whose values agree at all such points on the same absolute factor, including points over different $\alpha$. Call these the geometric labels. Write $\gamma$ for the permutation given by the $q$-power map on points and by the $q$-power map on coefficients of absolute factors.

---

<a id="4_geometric/1_labels::lem::dimension"></a>`lem::dimension` << [def::labels](#4_geometric/1_labels::def::labels)

**Lemma (Dimension and distribution of geometric labels).**
Put $g=\gcd(t,r)$. We have $r\mid d$ and $r\mid en_i$ for every $i$. For any fixed point $x$ in the fiber, evaluation at $x$ is an $L$-linear isomorphism

$$
U\longrightarrow \mathbb F_{q^g}\subset\Omega,\quad v\longmapsto v(x),\qquad
(Fv)(x)=v(x)^q .
$$

In particular $F(U)=U$, $\dim_L U=g$, and a uniform element of $U$ has a uniform value in $\mathbb F_{q^g}$ at $x$. Its values on the successive conjugates of the component through $x$ are the successive $q$-powers of this one value.

**Proof.**

1. **Components of the fiber.**
   Each absolute factor $G$ can be made monic in $Y$ since the leading coefficients in $Y$ multiply to one. Its total degree equals its $Y$-degree since this holds for $S$ and both degrees are additive under multiplication. Thus every $G$ has positive degree in $Y$ and meets every fiber. Squarefreeness over $E$ excludes repeated absolute factors and ensures that each point under consideration lies on a unique $G$.

   The product over any $\gamma$-orbit of absolute factors is defined over $L$. Irreducibility of $S$ gives a single orbit, so $r\mid d$. A root of the $i$-th local factor lies in the degree $n_i$ extension of $\iota_\alpha(E)$. Its point is fixed by $\gamma^{en_i}$, which must therefore fix its component. This proves $r\mid en_i$.

2. **Values and their converse.**
   For $v\in W$ one has $v(\gamma x)=v(x)^q=(Fv)(x)$ by the embedding rule. A geometric label is determined by its value $c$ on one component. We have $c^{q^r}=c$ by the component orbit and $c^{q^t}=c$ by the label restriction. Bézout’s identity for $r$ and $t$ gives $\mathbb F_{q^g}$ as the common fixed field.

   Conversely, prescribe any such $c$ on the component through $x$ and its successive $q$-powers on the conjugate components. For each $i$, the points of the $i$-th local factor form one orbit of length $en_i$. Indeed $\gamma$ cycles through the $e$ roots of $P$, and $\gamma^e$ cycles through the $n_i$ roots over any fixed $\alpha$.

   Choose one point of this orbit and pull its prescribed value back under $\iota_\alpha$. It belongs to $L_t$ and gives the required $v_i$ throughout the orbit. This constructs the inverse to evaluation. Frobenius acts bijectively on the value field, and a bijection preserves the uniform distribution. $\blacksquare$

---

<a id="4_geometric/1_labels::lem::extension"></a>`lem::extension` << [def::labels](#4_geometric/1_labels::def::labels)

**Lemma (Linear extension of Frobenius).**
Extend $W,U,F$ to $\Omega$ by extension of scalars and write $W_\Omega,U_\Omega,F$ for the results. In point coordinates, $W_\Omega$ consists of all assignments invariant under $\gamma^t$, and $U_\Omega$ consists of those assignments constant on each absolute component. We have

$$
(Fv)(x)=v(\gamma x)\qquad(v\in W_\Omega).
$$

On $W_\Omega/U_\Omega$, the operator $F$ has at most $t$ distinct eigenvalues and each eigenspace has dimension at most $s$.

**Proof.**

1. **Point coordinates.**
   On each local orbit, the embeddings of $L_t$ repeat with period $t$. The $t$ distinct embeddings identify $\Omega\otimes_L L_t$ with $\Omega^t$ by factoring a separable defining polynomial over $\Omega$. Hence the assignments on that orbit are precisely the $t$-periodic ones. The shift formula follows by $\Omega$-linearity from its validity on $W$.

   Componentwise constant assignments with this periodicity are determined by one value on each orbit of $\gamma^t$ on the $r$ components. Their dimension is $\gcd(t,r)$. They contain $U_\Omega$ and equality follows from [dimension](#4_geometric/1_labels::lem::dimension).

2. **Eigenspaces.**
   The map on $W_\Omega$ is a direct sum of $s$ cyclic shifts of length $t$. Thus $F^t=1$, and the kernel of $F-\zeta$ has dimension at most $s$ for every scalar $\zeta$, since one entry of an eigenvector determines a whole cycle. The cokernel has the same dimension. Passage to the quotient by $U_\Omega$ induces a surjection on cokernels, so the kernel dimension there is still at most $s$. This argument includes the case in which the characteristic divides $t$. $\blacksquare$

---

<a id="4_geometric/1_labels::def::numerator"></a>`def::numerator` << [def::labels](#4_geometric/1_labels::def::labels)

**Definition (Constant lifts and the numerator).**
For $b\in E$, let $\widehat b\in B$ have constant value $\iota_\alpha(b)$ modulo $(T-\alpha)^a$ for every root $\alpha$ of $P$. The Chinese remainder theorem over $\Omega$ gives a unique lift. The residues are Frobenius compatible, so its representative of degree less than $m_C$ has coefficients in $L$. This defines an $L$-algebra map.

For $v\in W$ put

$$
R_v=\sum_{i=1}^s \widehat v_i\, (S/J_i)(J_i)_Y\pmod C,
\qquad \deg_T R_v<m_C,\qquad \deg_Y R_v<d.
$$

Here a subscript $Y$ denotes differentiation. Extend $v\mapsto R_v$ linearly to $W_\Omega$. In any $L$-basis of $W$, let $v^-$ be obtained by applying inverse $q$-power Frobenius to the external coordinates. This is independent of the basis since changes of basis have entries in $L$. Apply the same superscript to polynomial coefficients, keeping the variables fixed. The matrix of $v\mapsto R_v$ over $L$ gives $R_{v^-}=R_v^-$.

---

<a id="4_geometric/1_labels::lem::branches"></a>`lem::branches` << [def::labels](#4_geometric/1_labels::def::labels), [def::numerator](#4_geometric/1_labels::def::numerator)

**Lemma (Branch values and componentwise constants).**
For $x=(\alpha,\beta)$ in the fiber, write $\phi_x\in\Omega[[T-\alpha]]$ for the root of $S$ with initial value $\beta$. Every $v\in W_\Omega$ satisfies

$$
R_v(T,\phi_x)\equiv v(x)S_Y(T,\phi_x)\pmod{(T-\alpha)^a}.
$$

If $v\in U_\Omega$ has value $c_G$ on the component $G$, then as polynomials

$$
R_v=\sum_{G\mid S} c_G(S/G)G_Y,\qquad \deg R_v<d,
$$

where the sum is over the monic absolute factors. At any simple point of a fiber lying on $G$ the ratio $R_v/S_Y$ has value $c_G$. For $v\in U$ the corresponding ratio for $Fv$ has value $c_G^q$.

**Proof.**

1. **Splitting the local factors.**
   Since $S_Y(\alpha,\beta)\ne0$, each next coefficient in the series $\phi_x$ is the unique solution of a linear equation with multiplier $S_Y(\alpha,\beta)$. The roots over $\alpha$ have pairwise unit differences. Their linear factors therefore multiply to $S$ in the series ring. Modulo $(T-\alpha)^a$ the factors with initial points in the $i$-th group multiply to $J_i$. Indeed these products descend by Frobenius compatibility and are unique, since on substitution of $\phi_x$ all factors outside its group are units.

   Differentiating the products of linear factors gives

   $$
   R_v\equiv \sum_{x=(\alpha,\beta)}v(x)\frac{S}{Y-\phi_x}
          \pmod{(T-\alpha)^a}
   $$

   for this fixed $\alpha$. Substitution at $\phi_x$ leaves just the claimed derivative term.

2. **Geometric labels.**
   When the labels are constant on each component, the sum over its branches equals $c_G(S/G)G_Y$. This holds above every root of $P$, so the polynomial identity holds modulo $C$. Each summand has total degree at most $d-1<m_C$. The chosen representative is therefore the polynomial itself. Evaluating on any simple fiber gives the stated ratio since only the summand for $G$ survives. For $v\in U$ the values of $Fv$ follow from [dimension](#4_geometric/1_labels::lem::dimension). $\blacksquare$
