---
namespace: 2_geometry/1_shear
imports: []
---

# A cubic shear and a single transposition

Let $L=\mathbb F_q$ and let $C$ be its algebraic closure. We consider a squarefree polynomial of total degree $d\ge 1$ in two variables over $L$. All constants in the probability bounds are absolute.

---

<a id="2_geometry/1_shear::def::shear"></a>`def::shear`

**Definition (Coordinates and shear).**
Choose a uniform vector in $L^2$ for the $X$ direction. Count the zero vector as a failure. Complete any other vector to a basis over $L$ and write $F(X,Y)$ in these coordinates. We call the direction regular if every absolutely irreducible factor $P$ of $F$ satisfies

$$
\deg_X P=\deg P,\qquad P_X\ne 0.
$$

Here subscripts on polynomials denote partial derivatives. Independently choose $c_1,c_2,c_3$ uniformly in $L$. Put

$$
G(Y)=c_1Y+c_2Y^2+c_3Y^3,\qquad X=T+G(Y).
$$

Whenever $\deg_X F=d$ and $c_3\ne 0$, write $S(T,Y)$ for $F(T+G(Y),Y)$ scaled to be monic in $Y$. Apply the same substitution and monic normalization to each factor. Geometric factors mean the individual absolutely irreducible factors over $C$, taken up to scalars.

---

<a id="2_geometry/1_shear::lem::zeros"></a>`lem::zeros`

**Lemma (Polynomial zero bound).**
A nonzero polynomial of total degree $m$ over $C$ vanishes on a uniform point of $L^j$ with probability at most $m/q$.

**Proof.**

The univariate case follows from the root bound. For $j>1$ and degree $a$ in the last variable, the leading coefficient has total degree at most $m-a$. Induction bounds the probability of losing this coefficient by $(m-a)/q$. Otherwise the probability of a zero at the last coordinate is at most $a/q$. $\blacksquare$

---

<a id="2_geometry/1_shear::lem::direction"></a>`lem::direction` << [def::shear](#2_geometry/1_shear::def::shear)

**Lemma (Direction and degree).**
The probability of an irregular direction or $c_3=0$ is at most $(2d+1)/q$. Whenever $\deg_X F=d$ and $c_3\ne 0$, each geometric factor of degree $h$ becomes a polynomial of total degree and $Y$ degree $3h$, and $S$ has both degrees equal to $3d$.

**Proof.**

The original polynomial remains squarefree over $C$. Normalize its geometric factors by a fixed monomial order. If a factor occurred twice, the product of its orbit under the $q$-power map on coefficients would divide the input twice over $L$. Each geometric factor has a nonzero partial derivative, since otherwise it would be a $p$-th power over $C$, where $p$ is the characteristic.

Apply [zeros](#2_geometry/1_shear::lem::zeros) to the original highest homogeneous part. Avoiding its zeros costs at most $d/q$ and preserves the degree of each factor in the $X$ direction. For each factor the vanishing of its directional derivative imposes at least one nonzero linear equation on the vector. There are at most $d$ factors. Finally $c_3=0$ has probability $1/q$.

If $\deg_X F=d$, additivity of degrees in a product gives $\deg_X P=\deg P$ for each factor, independently of the derivative condition. In a factor of degree $h$ the only monomial that can contribute degree $3h$ after substitution is $X^h$. Its contribution in this degree is a nonzero multiple of $c_3^hY^{3h}$. The substitution is invertible over $L$ and preserves factorization. $\blacksquare$

---

<a id="2_geometry/1_shear::lem::resultant"></a>`lem::resultant`

**Lemma (Degree of a resultant).**
Over any field, let $A(X,Y)$ be monic of degree $n$ in $X$ and of total degree $n$. If $B(X,Y)$ has total degree at most $m$, then $\operatorname{Res}_X(A,B)$ has degree at most $nm$ in $Y$.

**Proof.**

With a new variable $z$, the polynomials $z^n A(X/z,1/z)$ and $z^m B(X/z,1/z)$ have polynomial coefficients in $z$. The first is monic in $X$. Its roots are $z$ times the roots of $A(X,1/z)$, counted with multiplicities. Thus their resultant is $z^{nm}\operatorname{Res}_X(A,B)(1/z)$, which has no negative powers of $z$. $\blacksquare$

---

<a id="2_geometry/1_shear::def::point"></a>`def::point` << [def::shear](#2_geometry/1_shear::def::shear)

**Definition (Local parameter).**
Fix a regular direction. Scale $F$ and each geometric factor to be monic in $X$. On $P=0$ consider an affine point $A=(a,u)$ with $F_X(A)\ne 0$. Equivalently $P_X(A)\ne 0$ and no other geometric factor passes through $A$. At this point write

$$
X=a+\alpha_A(Y-u)+\beta_A(Y-u)^2+\cdots .
$$

Each coefficient is uniquely determined by substitution into $P$, since its multiplier is $P_X(A)$. In particular

$$
\alpha_A=-\frac{P_Y(A)}{P_X(A)},\qquad
\beta_A=-\frac{P_{20}(A)\alpha_A^2+P_{11}(A)\alpha_A+P_{02}(A)}{P_X(A)},
$$

where $P_{ij}(A)$ is the coefficient of $V^iW^j$ in $P(a+V,u+W)$. These rational functions have numerator and denominator degrees $O(d)$, with denominators dividing $P_X^3$.

For the projection $T=X-G(Y)$, vanishing of its linear term at $A$ means $G'(u)=\alpha_A$. Under this condition the order of $T-T(A)$ is two precisely when $\beta_A\ne c_2+3c_3u$.

---

<a id="2_geometry/1_shear::lem::tangency"></a>`lem::tangency` << [def::shear](#2_geometry/1_shear::def::shear), [def::point](#2_geometry/1_shear::def::point)

**Lemma (A critical point on each component).**
Fix a regular direction and a geometric factor $P$ of degree $h$. Except with probability $O(d^3/q)$, the projection on $P=0$ is separable and has an affine point $A=(a,u)$ with $F_X(A)\ne 0$ and $G'(u)=\alpha_A$. The same conclusions hold over an algebraic closure of $C(c_1,c_2,c_3)$ when the coefficients are independent indeterminates.

**Proof.**

1. **A nonconstant function.**
   In the function field of $P=0$ consider

   $$
   f=-P_Y/P_X-2c_2Y-3c_3Y^2.
   $$

   The element $Y$ is transcendental over $C$ since $P$ has positive $X$ degree. At least one of $2,3$ is nonzero in $C$. Modulo constants, the map $(c_2,c_3)\mapsto 2c_2Y+3c_3Y^2$ is therefore a nonzero linear map. The pairs making $f$ constant lie in a proper affine linear subspace if any exist. This costs at most $1/q$.

   Fix a pair for which $f$ is nonconstant. On $P=0$ the $Y$ derivative after the shear equals $P_X(c_1-f)$, which is nonzero in the function field. For $c_3\ne 0$ the transformed polynomial is irreducible of positive $Y$ degree with constant leading coefficient. It is thus separable over $C(T)$. We count $c_3=0$ as an additional failure of probability $1/q$.

2. **A fiber of the function.**
   Let $\delta(Y)=\operatorname{Res}_X(F,F_X)$. This is nonzero since each factor is separable in $X$ and the factors are distinct. By [resultant](#2_geometry/1_shear::lem::resultant) its degree is at most $d(d-1)$. Over every $u$ with $\delta(u)\ne 0$ all points of $F=0$ satisfy $F_X\ne 0$.

   For an indeterminate $w$ form

   $$
   B(Y,w)=\operatorname{Res}_X\bigl(P,P_Y+(w+2c_2Y+3c_3Y^2)P_X\bigr).
   $$

   Its degree in $w$ is $h$, with nonzero leading coefficient $\operatorname{Res}_X(P,P_X)$. Its degree in $Y$ is at most $h(h+1)$ by [resultant](#2_geometry/1_shear::lem::resultant) over $C(w)$. Substitution $w=f$ gives zero in the function field, since the two polynomials have the common root $X$ there.

   Remove the common factor in $C[Y]$ of all coefficients of $B$ as a polynomial in $w$, obtaining $B_1$. Then $B_1(Y,f)=0$ still holds. The polynomial $B_1$ has positive $Y$ degree, since a nonconstant function is transcendental over $C$. For each $u$ the polynomial $B_1(u,w)$ is nonzero by the removal of the common factor.

   Exclude the zeros of the leading $Y$ coefficient of $B_1$ and the zeros of $B_1(u,w)$ for the roots $u$ of $\delta$. This excludes at most $h(1+d(d-1))$ values of $w$.

   For any remaining $c_1$, the polynomial $B_1(Y,c_1)$ has a root $u$ with $\delta(u)\ne 0$. Since $P$ is monic in $X$, the vanishing of $B(u,c_1)$ yields a common root $a$ of the two defining polynomials. This gives the asserted point.

   With independent indeterminates the linear condition on the pair and all the excluded values of $c_1$ are avoided. The argument works over the algebraic closure of the field of the first two chosen coefficients $c_2,c_3$ before adjoining $c_1$. $\blacksquare$

---

<a id="2_geometry/1_shear::lem::isolation"></a>`lem::isolation` << [def::shear](#2_geometry/1_shear::def::shear), [def::point](#2_geometry/1_shear::def::point)

**Lemma (Isolation of the critical value).**
Fix a regular direction. Except with probability $O(d^8/q)$, every affine point $A=(a,u)$ with $F_X(A)\ne 0$ and $G'(u)=\alpha_A$ has order two for $T-T(A)$. At every other point of its fiber $F_X$ is nonzero and the linear term of the projection is nonzero. The conclusion holds also for independent indeterminates.

**Proof.**

1. **Parameterizations of the exceptions.**
   If the quadratic term also vanishes, the equations are

   $$
   c_1+2c_2u+3c_3u^2=\alpha_A,\qquad c_2+3c_3u=\beta_A.
   $$

   They express $c_1,c_2$ in terms of $A,c_3$.

   If a second point $B=(a',u')$ has the same value of $T$, then $u\ne u'$, since equality of both $Y$ and $T$ would force $a=a'$. If $F_X(B)\ne 0$ and the linear term vanishes at $B$, the equations are

   $$
   G'(u)=\alpha_A,\qquad G'(u')=\alpha_B,\qquad G(u)-G(u')=a-a'.
   $$

   These determine all three coefficients. Indeed, in the homogeneous system $G(Y)-G(u)$ is divisible by both $(Y-u)^2$ and $(Y-u')^2$. Its degree is at most three, so $G$ is constant and $G(0)=0$.

   If $F_X(B)=0$, fix $B$ and retain only the first and last equations. The determinant in $c_1,c_2$ is $-(u-u')^2$. Thus $A,c_3$ again determine the coefficients. There are at most $d^3$ choices of $B$, since its second coordinate is a zero of the polynomial $\operatorname{Res}_X(F,F_X)$ of degree at most $d(d-1)$, and $F$ is monic of degree $d$ in $X$.

2. **An equation for each image.**
   In each case the three coefficients are rational functions of either two curve points or one curve point and one free scalar. Even when the two points belong to the same component they use separate variables. The formulas above and the expressions in [point](#2_geometry/1_shear::def::point) give a common denominator nonzero on the indicated domain, with its degree and the three numerator degrees all $O(d)$.

   Substitute these formulas in all monomials in the three coefficients of total degree at most $l$, multiplying by the $l$-th power of the common denominator. Reduce in the first coordinate of each point by the monic equation of its component. Total degree does not increase, since that equation has total degree equal to its first-coordinate degree. Each reduced polynomial has degree $O(dl)$, with at most two unrestricted exponents and at most two exponents smaller than $d$. Their span has dimension at most

   $$
   O\bigl(d^2(dl+1)^2\bigr).
   $$

   For $l$ a sufficiently large absolute multiple of $d^4$, this is smaller than $\binom{l+3}{3}$. A linear dependence gives a nonzero polynomial in the three coefficients of degree at most $l$ vanishing throughout this image. Its vanishing persists over any extension of $C$.

3. **Counting.**
   There are at most $d$ choices for the component of $A$, at most $d^2$ ordered component pairs, and at most $d^4$ pairs consisting of the component of $A$ and a point $B$ with $F_X(B)=0$. The bound in [zeros](#2_geometry/1_shear::lem::zeros) gives a total probability $O(d^8/q)$. Independent indeterminates avoid all the equations. $\blacksquare$

---

<a id="2_geometry/1_shear::lem::transposition"></a>`lem::transposition` << [def::shear](#2_geometry/1_shear::def::shear)

**Lemma (A transposition supported on one component).**
Fix a regular direction. Except with probability $O(d^8/q)$, $c_3\ne 0$, $S$ is separable in $Y$, and the Galois group of its splitting field over $C(T)$ contains, for each geometric factor, a transposition of two roots of that factor fixing every other root of $S$. The same holds over $\overline{C(c_1,c_2,c_3)}(T)$ for independent coefficients.

**Proof.**

Apply [tangency](#2_geometry/1_shear::lem::tangency) to at most $d$ factors and use [isolation](#2_geometry/1_shear::lem::isolation). Distinct transformed factors remain distinct irreducible polynomials over the rational function field by monicity and Gauss's lemma. Thus their product is separable. The following argument applies over either algebraically closed constant field, denoted by $K$.

For each component take a critical point $A=(a,u)$ supplied by [tangency](#2_geometry/1_shear::lem::tangency) and write $t_0=a-G(u)$. At a point with $F_X\ne 0$ the local equation of the component has the form $X-x(Y)$ times a unit, by subtracting its value at the formal root $x(Y)$. Substituting $X=t_0+G(Y)$ shows that the multiplicity in the fiber equals the order of $x(Y)-G(Y)-t_0$. Consequently $S(t_0,Y)$ has exactly one double root $u$ and all its other roots are simple. Its leading coefficient is one.

Set $w=T-t_0$. Each simple root lifts uniquely to $K[[w]]$ by coefficient recursion. Divide out these monic linear factors. The remaining monic quadratic reduces to $(Y-u)^2$ modulo $w$. Its value at $Y=u$ has order one, since the other factors are units there and $S_T(t_0,u)$ is a nonzero scalar multiple of $F_X(A)$. After translating $u$ to zero its linear coefficient is divisible by $w$ and its constant coefficient has order one. Eisenstein's criterion gives irreducibility over $K((w))$.

Separability follows from that of $S$, including in characteristic two. The nonidentity automorphism of the quadratic extension exchanges its two roots and fixes the other roots. The quadratic roots belong to the chosen component, since all other components have only simple roots in the fiber. The subfield generated by all the roots over $K(T)$ is stable under this automorphism. Restriction gives the required transposition, including in characteristic two. $\blacksquare$
