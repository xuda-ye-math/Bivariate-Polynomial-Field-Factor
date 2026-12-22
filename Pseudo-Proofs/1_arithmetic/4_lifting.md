---
namespace: 1_arithmetic/4_lifting
imports:
  - 1_model.md
  - 2_costs.md
---

# Lifting over a closed point

Use a work field $L$ and the bit convention of [time](1_model.md#1_arithmetic/1_model::def::time). The displayed bit costs are for a small work field. For arbitrary $L=\mathbb F_q$, multiply each bit bound that omits $\log q$ by this factor, by the same [arithmetic](2_costs.md#1_arithmetic/2_costs::lem::arithmetic) bound. A further extension of degree $e$ introduces a factor $e$.

<a id="1_arithmetic/4_lifting::lem::coordinates"></a>`lem::coordinates` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Coordinate changes and division).**
A polynomial of total degree at most $d\ge1$ admits an invertible affine change of coordinates or a substitution $X=T+g(Y)$ with $\deg g\le3$ in $\widetilde O(d^2)$ bits. The inverse substitutions have the same bound. Division with remainder by a monic polynomial whose $Y$ degree equals its total degree costs $\widetilde O(d^2)$ bits when both degrees are at most $d$.

**Proof.**
An affine change is a bounded number of swaps, scalings, translations and linear shears by elimination on a two by two matrix. For the polynomial shear, split the coefficient list in $X$ at a middle power $X^j$. Translate the two parts recursively and multiply the upper part by $(T+g(Y))^j$.

At a node of width $w$ the rectangle has $T$ length $O(w)$ and $Y$ length $O(d+w)$. Powers can be computed by squaring. On each level the widths sum to $O(d)$, so [arithmetic](2_costs.md#1_arithmetic/2_costs::lem::arithmetic) gives the claimed cost.

When dividing by the stated monic polynomial, cancellation of a leading term in $Y$ never increases total degree. Hence both quotient and remainder of the dividend can be recovered by working modulo $T^{d+1}$. Apply reverse division over this coefficient ring. $\blacksquare$

---

<a id="1_arithmetic/4_lifting::def::fiber"></a>`def::fiber`

**Definition (Regular fiber).**
Let $S\in L[T,Y]$ be monic of $Y$ degree and total degree $d\ge1$. Let $P\in L[T]$ be monic irreducible of degree $e$. The fiber at $P$ is regular if $S\bmod P$ is squarefree in $E[Y]$, where $E=L[T]/P$. Write

$$
 S\bmod P=\prod_{i=1}^s J_{i,0},\qquad n_i=\deg_Y J_{i,0}
$$

for its distinct monic irreducible factors and their degrees. For $a\ge1$ write $C=P^a$, $m_C=ae$ and $B=L[T]/C$. Representatives modulo a monic polynomial have degree less than its degree in the division variable.

---

<a id="1_arithmetic/4_lifting::lem::lift"></a>`lem::lift` << [def::fiber](#1_arithmetic/4_lifting::def::fiber), [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Products in the fiber).**
Given the factors in a regular fiber, there are unique monic $J_i\in B[Y]$ of degrees $n_i$ reducing to $J_{i,0}$ and satisfying $\prod_i J_i=S\bmod C$. After the input has been reduced modulo $C$, the lifts, all leaf remainders of a polynomial of $Y$ degree below $d$, and reconstruction from these remainders each cost $\widetilde O(m_Cd)$ bits. One can use any pair of complementary coprime monic products at the starting fiber in place of the full list.

**Proof.**
At a node of the product tree write the required monic polynomial as $A$. Start with two coprime factors $U,V$ modulo $P$ and the inverse $I$ of $V\bmod U$ from extended gcd. Suppose the factorization and inverse hold to precision $P^j$. Work next modulo $P^{\min(2j,a)}$. Form

$$
       W=A-UV,\qquad U_1=IW\bmod U,\qquad
       V_1=(W-VU_1)/U .
$$

The error is a multiple of $P^j$. Hence $VU_1=W\bmod U$ at the new precision. Both corrections are multiples of $P^j$, and each has degree less than the corresponding monic factor. Their product vanishes at the new precision.

These conditions determine the corrections uniquely by reducing the correction equation modulo $U$ and using invertibility of $V$. Replace $U,V$ by their corrected values. Reduce $I(2-VI)$ modulo the new $U$ to update the inverse. The inverse error squares, so this also works in characteristic two.

At a node of $Y$ degree $v$, a product or monic division at full precision costs $\widetilde O(m_Cv)$ by [arithmetic](2_costs.md#1_arithmetic/2_costs::lem::arithmetic). The initial inverse costs $\widetilde O(ev)$. Split the leaves into halves by count and descend with the lifted factors. Degrees sum to $d$ at each depth. Remainders use the same tree. For reconstruction from residues $R_U,R_V$, one may use

$$
              R_V+V\big(I(R_U-R_V)\bmod U\big).
$$

The degree is less than $\deg U+\deg V$. This proves all costs, including a single leaf or a pair. Reducing the original dense $S$ first costs $\widetilde O(d(d+m_C))$ bits. $\blacksquare$

---

<a id="1_arithmetic/4_lifting::lem::trace"></a>`lem::trace` << [def::fiber](#1_arithmetic/4_lifting::def::fiber), [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Relative traces).**
For a polynomial $Q\in B[Y]$ of degree below $d$, all the traces

$$
 z_i=\operatorname{Tr}_{(B[Y]/J_i)/B}(Q)
$$

cost $\widetilde O(m_Cd)$ bits given the lifts. Moreover for arbitrary scalars $u_i\in B$, put

$$
 R=\sum_i u_i(S/J_i)(J_i)_Y,\qquad
 V=\big[QS/Y^d\big]_{\ge0}
$$

in $B[Y]$, where brackets take the polynomial part at infinity in $Y$. Then

$$
             [Y^{d-1}]\,(QR)
            =\sum_i u_i\operatorname{Tr}_{(B[Y]/J_i)/B}(V).
$$

**Proof.**
At a leaf take the remainder of $Q$ by [lift](#1_arithmetic/4_lifting::lem::lift). The first $n_i$ terms of the Laurent expansion of $(J_i)_Y/J_i$ are the traces of $1,Y,\ldots,Y^{n_i-1}$ as coefficients of $Y^{-1},\ldots,Y^{-n_i}$. This follows by summing over the roots.

To justify the calculation over $B$, one may extend constants to split $P$ and the residual polynomials. Then $B$ becomes a product of truncated polynomial rings and distinct roots lift uniquely by the two-factor argument. Scalar extension is injective and preserves the matrix trace. A reversed series division at each leaf and one dot product give the first assertion.

In the same splitting, $(J_i)_Y/J_i$ is a sum of $1/(Y-\phi)$ over its roots. For each root the coefficient of $Y^{d-1}$ in $QS/(Y-\phi)$ is $V(\phi)$ by expansion at infinity. This proves the identity. The product $QR$ here is taken before any reduction in $Y$. $\blacksquare$

---

<a id="1_arithmetic/4_lifting::lem::contact"></a>`lem::contact`

**Lemma (A common lifted factor).**
Let $A,R\in E[X,Y]$ have total degrees at most $h$. Suppose $A$ is monic in $Y$ of $Y$ degree $\deg A$, irreducible, and $A(0,Y)$ is squarefree. If a monic factor of its lift of degree $k$ divides $R$ modulo $X^a$ and $ak>h^2$, then $A$ divides $R$.

**Proof.**
Otherwise the resultant in $Y$ is nonzero of degree at most $h^2$ in $X$. For total degrees $u,v$ the sharper bound $uv$ follows from the Sylvester determinant. If the respective $Y$ degrees are $b,c$, every term uses $c$ coefficients of the first polynomial and $b$ of the second, with sum of their $Y$ indices $bc$. Thus its $X$ degree is at most $cu+bv-bc\le uv$.

Lift the specified factor and its coprime complement completely over $E[[X]]$. In the corresponding product decomposition of $E[[X]][Y]/A$, multiplication by $R$ on the first free summand of rank $k$ has all entries divisible by $X^a$. Its determinant contributes at least $ak$ to the order of the resultant. This contradicts the degree bound. $\blacksquare$

---

<a id="1_arithmetic/4_lifting::lem::gcd"></a>`lem::gcd` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Bivariate gcd).**
For $q>(n+2)^6$, two polynomials of degrees at most $n\ge1$ over $L=\mathbb F_q$, at least one nonzero, admit a normalized gcd in expected $\widetilde O(n^2\log q)$ bits. The same bound holds for an exact quotient of polynomials of these degrees.

**Proof.**
Handle zero and constant arguments directly. Choose a uniform direction in $L^2$ as the new $Y$ axis and complete it to a basis. Require both $Y$ degrees to be full and scale to be monic. The two leading forms exclude at most a fraction $2n/q$ of the directions, including the zero vector. Every divisor can now be made monic with full $Y$ degree. This gives exact division by [coordinates](#1_arithmetic/4_lifting::lem::coordinates).

For the gcd, sample $n+1$ independent points in $L$ and require distinctness. Specialize $T$ there and compute the monic univariate gcds. Require the same degree at every point. Interpolate their coefficients and require full $Y$ degree and exact divisibility into both inputs. Undo the change and normalize. Restart on any failure.

The true monic gcd specializes without degree loss and divides every fiber gcd. A candidate passing the tests therefore has degree at least that of the true gcd and divides it. Conversely, the resultant of the two coprime cofactors is nonzero of degree at most $n^2$ by the determinant estimate in [contact](#1_arithmetic/4_lifting::lem::contact).

Away from its zeros every fiber gcd is the specialization of the true gcd, so interpolation succeeds. The additional failure probability is at most $(n+1)n^2/q+\binom{n+1}{2}/q$. Each trial costs $\widetilde O(n^2\log q)$ bits by multipoint evaluation, extended gcd and interpolation from [arithmetic](2_costs.md#1_arithmetic/2_costs::lem::arithmetic), and by the division bound. $\blacksquare$
