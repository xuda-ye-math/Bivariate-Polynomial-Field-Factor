---
namespace: 6_multivariate/5_absolute
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/3_fields.md
  - ../3_ordinary/5_factorization.md
  - 1_tables.md
  - 2_planes.md
  - 3_ordinary.md
  - 4_norms.md
---

# Absolute representatives and the constant field

We use the field length bound<sup>[small](4_norms.md#6_multivariate/4_norms::def::small)</sup> relative to the full input. For a factor of degree $h$, the plane calculation can spend $\widetilde O(h^3)$ bits since $r\ge3$. This permits ordinary bivariate factorization over a degree $h$ extension.

---

<a id="6_multivariate/5_absolute::lem::plane"></a>`lem::plane` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [6_multivariate/4_norms::def::small](4_norms.md#6_multivariate/4_norms::def::small)

**Lemma (An absolute factor of the plane section).**
Let $1\le h\le d$ and suppose $[L:K]$ is prime to $h$. Use the supplied inclusion of $K$ in $L$ and its inverse on the image. Given $f\in L[x,Y]$ monic of full degree $h$ in $Y$, one can test irreducibility over $L$. If irreducible, one can determine its number $e$ of absolute factors and produce one such factor $A$, monic of full degree $a=h/e$ in $Y$. The output field has the form

$$
K_e=K[\theta],\qquad E=L[\theta],\qquad [K_e:K]=[E:L]=e .
$$

The same defining polynomial over $K$ presents both extensions. The expected bit cost is $\widetilde O(h^3)$.

**Proof.**

1. **A sufficient extension.**
   Test by ordinary bivariate factorization over $L$ using [main](../3_ordinary/5_factorization.md#3_ordinary/5_factorization::thm::main). If $f$ is irreducible, its absolute factors form one orbit of length $e\mid h$ by [orbit](../1_arithmetic/1_model.md#1_arithmetic/1_model::lem::orbit). All are therefore defined over the degree $h$ extension $L_h/L$. They have full degree $a$ in $Y$ by additivity of degrees.

   Build $L_h$ by testing random monic polynomials over $L$ for irreducibility. The criterion and count in [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling) give at most $2h$ trials in expectation. Each test uses at most $h$ successive $q$-powers in the degree $h$ quotient and $O(h)$ univariate gcds. By [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic) the total expected bit cost is $\widetilde O(h^3)$.

2. **A single prime field basis.**
   Put $w=[L:\mathbb F_p]$. Choose a uniform element of $L_h$ until its first $hw$ powers starting with one are independent over $\mathbb F_p$. The same subfield count gives constant expected trials. Ordinary elimination computes the defining polynomial and both coordinate maps in $\widetilde O(h^3)$ expected bits since $w$ is polylogarithmic in $B_r(d)+2$.

   Record the images of the $w$ basis elements of $L$. Each coefficient of $f$ then enters the new basis in $\widetilde O(h)$ bits, so the entire conversion costs $\widetilde O(h^3)$.

   Apply [main](../3_ordinary/5_factorization.md#3_ordinary/5_factorization::thm::main) over $L_h$, whose element length is $\widetilde O(h)$. The expected bound on a degree $h$ input is again $\widetilde O(h^3)$. This call allows arbitrary field length relative to $h$. Its output is the absolute factorization, so we know $e$. For $e=1$ return $A=f$, $\theta=0$ and the defining polynomial $Z$.

3. **The smaller power basis.**
   Let $\sigma$ act by the $|K|$-power map. The fixed space of $\sigma^e$ in $L_h$ is the field $K_e$. Compute it over $\mathbb F_p$ by applying $e$ successive powers to each basis element and taking the kernel of the resulting matrix minus the identity. This costs $\widetilde O(eh^2+h^3)$ bits, since one $\sigma$ costs $\widetilde O(h)$ bits.

   Choose uniform $\theta$ in this space. Because $[L:K]$ is prime to $e$, the degree of $\theta$ over $L$ equals its degree over $K$. Indeed on $K_e$ the $q$-power is a generator of the same cyclic group as $\sigma$. Test for degree $e$ by taking the columns

   $$
   b_j\theta^i,\qquad 0\le i<e,\quad 1\le j\le w,
   $$

   in the single prime field basis of $L_h$, where the $b_j$ form the basis of $L$. Require rank $ew$ and resample on failure. The probability of full degree is at least one half by [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling). Compute a left inverse of this $hw$ by $ew$ matrix and apply it to $\theta^e$. This gives the minimal polynomial over $L$, which equals the one over $K$ by equality of the degrees. These steps cost $\widetilde O(h^3)$ expected bits.

   Select one factor and divide by its leading $Y$ coefficient. Its coefficients belong to $E$, the unique degree $e$ subfield over $L$. Apply the same left inverse directly to each of them. The cost per coefficient is $\widetilde O(he)$ bits. The total $\widetilde O(he a^2)$ is within $\widetilde O(h^3)$ even for small $e$. $\blacksquare$

---

<a id="6_multivariate/5_absolute::lem::representative"></a>`lem::representative` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [6_multivariate/2_planes::def::section](2_planes.md#6_multivariate/2_planes::def::section), [6_multivariate/4_norms::def::small](4_norms.md#6_multivariate/4_norms::def::small)

**Lemma (An absolute representative in its smallest field).**
Under the [field length bound](4_norms.md#6_multivariate/4_norms::def::small), let $H\in K[X_1,\ldots,X_r]$ be irreducible and normalized of degree $1\le h\le d$. One can compute a normalized absolute representative $G$ over its smallest field $K_e/K$, with the defining polynomial of this field, in Las Vegas expected bit time $\widetilde O(B_r(h))$.

**Proof.**

1. **Choice of a plane.**
   Choose $L$ by [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling) with coprimality parameter $h$ and the size bound for the original $d$. The extension degree is polylogarithmic and the coefficient maps on $K$ have polylogarithmic cost. The absolute factors of $H$ form one orbit under $\sigma$, the coefficient $|K|$-power map. The orbit length divides $h$. Thus the coefficient $q$-power map $\gamma=\sigma^{[L:K]}$ is still transitive, and $H$ remains irreducible over $L$.

   Draw a [section](2_planes.md#6_multivariate/2_planes::def::section), requiring full degree in $Y$. Write $S(T,Y)$ for the transformed $H$ made monic in $Y$. Require $S_0$ squarefree. Test $f=S(\eta x,Y)$ for irreducibility over $L$ by [plane](#6_multivariate/5_absolute::lem::plane). On any failure restart from a new section. On success obtain $A,e,a,\theta,E$ as there. If $e=1$, the plane polynomial is absolutely irreducible. A factorization of $S$ would preserve positive degrees on this plane. Hence return $H$ itself over $K$ with $\theta=0$.

2. **One lifted factor.**
   For $e>1$ use the coprime monic pair

   $$
   A(0,Y),\qquad S_0/A(0,Y)
   $$

   over $E$. Lift the pair for $S$ to transverse degree $a$ and take the first standard representative $J(T,Y)$. Require $\deg J=a$ and $J(\eta x,Y)=A(x,Y)$. Use [norm](4_norms.md#6_multivariate/4_norms::lem::norm) with zero perturbation to check the polynomial identity

   $$
   S=\prod_{i=0}^{e-1}\gamma^i J .
   $$

   Restart on failure. Each test is exact. The plane restriction proves $J$ absolutely irreducible because it preserves total degree. The factors in the product are distinct since their monic restrictions are distinct. Thus the accepted $e$ is precisely the number of absolute factors of $H$.

3. **Original coordinates.**
   Undo the coordinate change on $J$ over $E$ and normalize in the original lexicographic order to get $G$. The $\sigma$-orbit now has length exactly $e$, since all normalized absolute factors of $H$ form one orbit. Hence the coefficients generate $K_e$. Their coordinates in the basis of powers of $\theta$ over $L$ already belong to $K$, by uniqueness of expansion in that same basis over $K$. Read those coordinates using the inverse of the inclusion $K\to L$. This argument uses normalization after undoing the affine change, which may itself have parameters outside $K$.

4. **Success and cost.**
   On the event of [good](2_planes.md#6_multivariate/2_planes::lem::good), the geometric factors restrict bijectively and equivariantly to those of $f$. Then $f$ is irreducible over $L$, and the component corresponding to $A$ is defined over $E$ in the transformed coordinates. Its monic form of degree $a$ satisfies the lifting problem with its complement. Uniqueness makes all tests succeed. Thus the expected number of sections is bounded by a constant.

   The plane cost $\widetilde O(h^3)$ fits $\widetilde O(B_r(h))$ since $h^3\le6B_r(h)$. To lift, copy only the coefficients of $S$ through transverse degree $a$ into $E$. By [lifting](1_tables.md#6_multivariate/1_tables::lem::lifting) this and the lifting together cost $\widetilde O(ehB_{r-1}(a))$ bits. The first factor of the binomial product gives

   $$
   \frac{B_{r-1}(a)}{B_{r-1}(h)}
       \le\frac{a+1}{h+1}\le\frac2e.
   $$

   Thus [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes) puts this cost within the bound. The affine changes and restrictions use [coordinates](1_tables.md#6_multivariate/1_tables::lem::coordinates) over $L$ on a table of degree $h$ and over $E$ on a table of degree $a$. The latter costs $\widetilde O(e B_r(a))$ bits, also within the bound. The remaining norm check has the required cost directly. $\blacksquare$

---

<a id="6_multivariate/5_absolute::lem::constants"></a>`lem::constants` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [6_multivariate/4_norms::def::small](4_norms.md#6_multivariate/4_norms::def::small)

**Lemma (A rational generator of the constant field).**
For $H$ and the output of [representative](#6_multivariate/5_absolute::lem::representative), retain the working coordinates of $E=L[\theta]$. The field of elements algebraic over $K$ in

$$
\operatorname{Frac}\bigl(K[X_1,\ldots,X_r]/(H)\bigr)
$$

is a copy of $K_e$. The image of $\theta$ can be given by a quotient of two polynomials over $K$ of degrees less than $h$, in $\widetilde O(B_r(h))$ expected bits.

**Proof.**

1. **Embedding into a geometric component.**
   Take an algebraic closure $\Omega$ containing the given fields. Reduction modulo $G$ embeds the displayed function field into $\operatorname{Frac}(\Omega[X_1,\ldots,X_r]/(G))$. Indeed, any polynomial over $K$ divisible by $G$ is divisible by its full conjugate product $H$. The quotient belongs to $K[X_1,\ldots,X_r]$ by uniqueness and Frobenius invariance.

   In the larger field every element algebraic over $K$ is a scalar, because its polynomial splits over $\Omega$. The coefficient $|K|^e$-power automorphism fixes $G$ and fixes the embedded function field pointwise. Hence such a scalar in the image belongs to $K_e$. If $e=1$, this proves the assertion, with generator zero and quotient $0/1$.

2. **An element giving the reverse inclusion.**
   Choose a coordinate derivative $\partial$ such that $\partial H\ne0$. Some exponent is prime to $p$, since $H$ is irreducible over a perfect field. This derivative is nonzero modulo $G$ by the divisibility argument and $\deg(\partial H)<h$.

   Apply [norm](4_norms.md#6_multivariate/4_norms::lem::norm) to $G$ and $V=\theta\,\partial G$ in the original coordinates. Put $G_i=\gamma^iG$, where $\gamma$ raises coefficients to $q$. The constant and linear coefficients in $\epsilon$ are respectively

   $$
   H=\prod_{i=0}^{e-1}G_i,\qquad
   P=\sum_{i=0}^{e-1}(\gamma^i\theta)(\partial G_i)\prod_{j\ne i}G_j .
   $$

   Both lie over $K$. In fact the pairs $(G_i,\gamma^i\theta)$ form a complete orbit under the $|K|$-power map because $[L:K]$ is prime to $e$. Also $\deg P<h$. Reducing the displayed expression and the derivative of the product modulo $G$ gives

   $$
   P\equiv \theta\,\partial H\pmod G.
   $$

   Thus $P/\partial H$ maps to $\theta$ under the embedding. Its image generates $K_e$, proving both the reverse inclusion and the formula. Scanning positive indices, computing these two derivatives and including the coefficients of $G$ in $E$ cost $\widetilde O(B_r(h)+eB_r(h/e))$ bits. The norm and the return of its $K$ coordinates have the required cost by [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes). $\blacksquare$

---

<a id="6_multivariate/5_absolute::cor::absolute"></a>`cor::absolute` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [6_multivariate/4_norms::def::small](4_norms.md#6_multivariate/4_norms::def::small)

**Corollary (Absolute factors and constants).**
Let $r\ge3$ and suppose

$$
M\le\log_2^{O(1)}\biggl(\binom{d+r}{r}+2\biggr).
$$

In Las Vegas expected bit time $\widetilde O\bigl(\binom{d+r}{r}\bigr)$ one can compute the ordinary factorization with multiplicities and, for each normalized ordinary factor $H$, one normalized absolute factor, its smallest coefficient field in a power basis over $K$, and the embedding of this field as the full constant field of the function field of $H$. The image of the field generator is given by a numerator and denominator of degrees less than $\deg H$. Coefficient Frobenius specifies the remaining absolute factors.

**Proof.**

Use [ordinary](3_ordinary.md#6_multivariate/3_ordinary::cor::ordinary). Its two cost terms satisfy the displayed time bound since $M$ is polylogarithmic in the table length and $d\le B_r(d)$. Apply [representative](#6_multivariate/5_absolute::lem::representative) and [constants](#6_multivariate/5_absolute::lem::constants) once per distinct ordinary factor. Each member of an absolute orbit has the multiplicity of its ordinary factor. The degrees of the distinct ordinary factors sum to at most $d$, so [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes) bounds the sum of all costs and output lengths. $\blacksquare$
