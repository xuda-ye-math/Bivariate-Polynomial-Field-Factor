---
namespace: 7_extensions/1_subfields
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../5_absolute/1_norm.md
  - ../6_multivariate/1_tables.md
  - ../6_multivariate/4_norms.md
---

# A common system of subfields

We consider an optional output for factorizations over extensions. Use a total degree table in $r\ge2$ variables with $B_r(d)=\binom{d+r}{r}$.

In this chapter the element length of $K$ is at most a fixed power of $\log(B_r(d)+2)$ and the tilde suppresses powers of that logarithm, as in [dense](../6_multivariate/1_tables.md#6_multivariate/1_tables::def::dense) and [small](../6_multivariate/4_norms.md#6_multivariate/4_norms::def::small). The table rules there include $r=2$ in the arguments that use only one or more transverse variables.

---

<a id="7_extensions/1_subfields::def::catalog"></a>`def::catalog` << [1_arithmetic/1_model::def::absolute](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::absolute), [6_multivariate/1_tables::def::dense](../6_multivariate/1_tables.md#6_multivariate/1_tables::def::dense)

**Definition (One representative for each splitting).**
For an ordinary irreducible factor $H$ of degree $n$, fix one normalized absolute factor $G$ with coefficient field $K_e/K$ of degree $e$. Write $\gamma$ for the coefficient Frobenius over $K$. For each $g\mid e$ store the dense polynomial

$$
            H_g=\prod_{\substack{0\le j<e\\g\mid j}}\gamma^j G
                          \in K_g[\boldsymbol X].
$$

The coefficient fields are subfields of the same $K_e$ for this factor, specified by generators in its power basis. Distinct $H$ may use independent presentations. We do not require an embedding into any additional field supplied from outside.

---

<a id="7_extensions/1_subfields::lem::bases"></a>`lem::bases` << [def::catalog](#7_extensions/1_subfields::def::catalog)

**Lemma (Prime power axes).**
Take a work field $L/K$ of degree prime to $e$ and polylogarithmic length, large enough for the table operations. One can prepare all the coefficient fields in expected $\widetilde O(e^2)$ bits. Factor $g$ into powers $c$ of distinct primes, with $w(g)$ factors. Use one power basis axis of length $c$ for each. This gives compatible inclusions for $a\mid g$ with $\gcd(a,g/a)=1$ by adjoining constant coordinates. The same assertions hold after extending scalars to $L$.

**Proof.**
There are at most $\log_2 e$ prime powers greater than one dividing $e$, counting all powers separately. Enumerate them by trial division. For each such $c$ choose $\theta_c\in K_e$ of degree $c$ over $K$ and compute its minimal polynomial by [coordinates](../5_absolute/1_norm.md#5_absolute/1_norm::lem::coordinates), at cost $\widetilde O(e^2)$ bits per choice. The proof there uses only a polylogarithmic number of bits per element of the base field, here measured in the original table length.

The tensor product over $K$ of the fields $K[\theta_c]$ for the maximal prime powers of $g$ maps isomorphically to $K_g$ by multiplication. Indeed the degrees are pairwise coprime, so their compositum has degree their product, equal to the dimension of the tensor product. As $[L:K]$ is coprime to $e$, the same proof gives the field $L K_g$ after extension. Store the list of axes for each divisor together with the shared generators. $\blacksquare$

---

<a id="7_extensions/1_subfields::lem::arithmetic"></a>`lem::arithmetic` << [def::catalog](#7_extensions/1_subfields::def::catalog)

**Lemma (Arithmetic in these coordinates).**
For coefficients in $L K_g$ write $w=w(g)$. A product of polynomials of length $v$ or a monic division of these lengths costs $\widetilde O(2^w gv)$ bits. A coefficient Frobenius over $L$ takes $\widetilde O(g)$ bits per coefficient. Inversion of one nonzero field element costs $\widetilde O(g^2)$ bits. Over $K_g$ the statements hold with $K$ in place of $L$.

**Proof.**
In [bases](#7_extensions/1_subfields::lem::bases) coordinates pack products with axis lengths $2c-1$ and one further polynomial axis of length $O(v)$. The total packed length is at most $O(2^w gv)$. As in [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic), allocate enough bits per digit for all summands.

Reduce along each axis by its monic defining polynomial. The total length on each pass is bounded by the packed length, and there are $w\le\log_2 g$ such passes. The argument for monic division uses only multiplication and addition with known inverse leading coefficient.

Frobenius is the tensor product of the power maps on the axes. On a line of length $c$, exponentiate the represented element modulo the corresponding defining polynomial in $\widetilde O(c)$ bits. Applying these maps successively to all lines costs $\widetilde O(g)$ bits, including the cases $g=1$ and $w=0$.

For inversion let $\sigma$ be this Frobenius. For $z\ne0$, compute $U_j=\prod_{i<j}\sigma^i z$, starting with $U_0=1,U_1=z$, by

$$
           U_{2j}=U_j\sigma^j(U_j),\qquad
           U_{2j+1}=U_{2j}\sigma^{2j}(z).
$$

To reach $U_{g-1}$, following the binary digits, this uses $O(\log(g+1))$ multiplications and $O(g)$ single Frobenius applications, since the successive prefix lengths sum to $O(g)$. Now $z\sigma(U_{g-1})$ is the nonzero norm to $L$, read in the constant coordinate. Divide $\sigma(U_{g-1})$ by this scalar. Since $2^w\le g$, this gives the asserted cost. $\blacksquare$

---

<a id="7_extensions/1_subfields::lem::gcd"></a>`lem::gcd` << [def::catalog](#7_extensions/1_subfields::def::catalog)

**Lemma (One gcd).**
A monic gcd of two univariate polynomials of lengths at most $v$ over $L K_g$, not both zero, costs $\widetilde O(2^{w(g)}gv+g^2)$ bits.

**Proof.**
Run the polynomial half-gcd algorithm of [Euclid](../references.md#references::ref::Euclid), keeping each polynomial as a coefficient table divided by one nonzero field element. This representation also applies separately to the four entries of a transformation matrix.

Addition clears two denominators by scalar multiplications. Products multiply the two denominators. Shifts, truncations, taking leading coefficients and testing for zero use the numerator and retain its denominator when needed. A scalar reciprocal interchanges numerator and denominator.

For division reverse the divisor and invert the series by doubling, starting with the reciprocal of its constant term in this representation. Every doubling uses a bounded number of additions, multiplications and truncations on whole polynomials. Thus each polynomial still has just one denominator. In the half-gcd recursion all branching decisions about degrees are unchanged.

Each operation on tables of length $v'$ now uses $\widetilde O(2^{w(g)}gv')$ bits by [arithmetic](#7_extensions/1_subfields::lem::arithmetic). The two recursive calls at half length and the quasi-linear division and matrix steps give the first term of the bound. Only the final conversion of the monic gcd needs an actual coefficient inversion, giving the second term. $\blacksquare$
