---
namespace: 5_absolute/4_large
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/3_fields.md
  - ../1_arithmetic/4_lifting.md
  - ../1_arithmetic/5_expansion.md
  - ../2_geometry/2_specialization.md
  - ../2_geometry/3_cycles.md
  - ../3_ordinary/4_squarefree.md
  - 1_norm.md
  - 3_small.md
---

# Using a single local factor

For the larger divisors in [test](3_small.md#5_absolute/3_small::def::test) we need only a single relation. We use the bit convention of [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time). All tests have exact answers whenever they return.

---

<a id="5_absolute/4_large::prop::middle"></a>`prop::middle` << [5_absolute/3_small::def::test](3_small.md#5_absolute/3_small::def::test), [1_arithmetic/4_lifting::def::fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Proposition (Intermediate divisors).**
For $n^{3/5}<t<n^{9/10}$ an attempt takes expected $\widetilde O(n^2)$ bits. The probability of completion is bounded below by an absolute positive constant for sufficiently large $n$.

**Proof.**
Use [shear](3_small.md#5_absolute/3_small::lem::shear), so $d=3n$ and $h=d/t$. Take $e=t$ and sample $E=L_t$ and $\alpha$ in a single prime field basis by [absolute_point](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::absolute_point). Compute the fiber by [specialization](../1_arithmetic/5_expansion.md#1_arithmetic/5_expansion::cor::specialization) at length one.

Restart on an irregular fiber. Use [univariate](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::univariate) through degree $h$ and return a negative answer if the factors found do not exhaust the fiber. Otherwise choose a factor of largest degree $k$. Restart if $k<h/128$.

For a good shear as in [good](../2_geometry/2_specialization.md#2_geometry/2_specialization::def::good), let $N_j$ count degree $j$ local factors and count zero on irregular fibers. Since $h/t\le3$ and $q>(3n+2)^{1000}$, we have $(3n)^{2j}\le q^{t/2}$ for $j\le h$.

By [cycles](../2_geometry/3_cycles.md#2_geometry/3_cycles::prop::cycles) and the full absolute degree sampling bound of [absolute_point](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::absolute_point), $\mathbb E N_j\le 6r/j$, with $N_j=0$ unless $r\mid tj$. This uses the estimate for an unconditioned uniform element before imposing full absolute degree. Thus

$$
     \mathbb E\sum_{j<h/128} jN_j
          \le 6r\bigg\lfloor\frac{h\gcd(t,r)}{128r}\bigg\rfloor
          \le \frac{6d}{128}.
$$

For a regular fiber with every local degree below $h/128$ the sum is $d$. Its probability is at most $6/128$. The bad shear and irregular fiber probabilities together are $O(n^{15}/q+d^2/q^t)$. No conditioning on $t\mid r$ was used.

Put $x=T-\alpha$ and $a=1+\lfloor h^2/k\rfloor\le128h+1$. Compute $S(\alpha+x,Y)\bmod x^a$ and lift the chosen factor and its complement to this precision by [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift). Write $J$ for the monic lift of degree $k$. Seek a nonzero $G\in E[x,Y]$ of total degree at most $h$ satisfying

$$
                         G=0\bmod (x^a,J).
$$

If $t\mid r$, the unique factor of the translated $S$ over $E$ containing that local factor is irreducible of degree $h$. It supplies a relation and divides every relation by [contact](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::contact), since $ak>h^2$. Thus every solution is a scalar multiple of this factor.

Form the $(h+1)$ by $k$ polynomial matrix of coefficients of $Y^j\bmod J$ for $0\le j\le h$, reducing modulo $x^a$. Use [approximants](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::approximants) with all orders $a$ and row shifts $j$. The sum of orders $ak>h^2$ is at least $h+1$. Shifted degree is exactly total degree for the associated polynomial in $x,Y$. A row of least shifted degree in the basis therefore decides existence and supplies a solution when one exists.

Return a negative answer if there is no solution of the required degree or the chosen one cannot be scaled to be monic of $Y$ degree $h$. Otherwise take a regular fiber $T=c$ over $L$, by random evaluation and a gcd as in [seed](3_small.md#5_absolute/3_small::lem::seed).

Use $G(c-\alpha,Y)$ as a seed for [verify](1_norm.md#5_absolute/1_norm::prop::verify) with $u=t$ and $b=t$. Return a negative answer on failed verification and a positive one with the recovered factor otherwise. If $t\mid r$, uniqueness proved above forces verification to succeed. Conversely successful verification implies $t\mid r$.

The expected costs of closed point preparation and truncated factorization are bounded by

$$
             \widetilde O\big(t^{2+o(1)}+dt\sqrt h\,n^{o(1)}\big).
$$

Here $dt\sqrt h=O(n^{39/20})$. Expansion and lifting cost $\widetilde O(d(d+ta))=\widetilde O(n^2)$ bits by [specialization](../1_arithmetic/5_expansion.md#1_arithmetic/5_expansion::cor::specialization). The powers of $Y$ modulo $J$ can be generated by successive multiplication in $\widetilde O(thka)$ bits. Matrix work costs

$$
          \widetilde O(th^{\omega-1}ka)
              \subseteq\widetilde O(th^{\omega+1})
              \subseteq\widetilde O(n^{1+2\omega/5}).
$$

This is within the bound since $\omega<7/3$. Seed evaluation costs $\widetilde O(th^2)$ and verification and inverse substitution cost $\widetilde O(n^2)$ bits. $\blacksquare$

---

<a id="5_absolute/4_large::prop::large"></a>`prop::large` << [5_absolute/3_small::def::test](3_small.md#5_absolute/3_small::def::test), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Proposition (Large divisors).**
For $t\ge n^{9/10}$ the divisibility test can always be completed in expected $\widetilde O(n^2)$ bits.

**Proof.**
Use [line](../3_ordinary/4_squarefree.md#3_ordinary/4_squarefree::lem::line) to take affine coordinates with $T=0$ regular and make $S$ monic. Here $d=n$ and $h=d/t$. Factor $S(0,Y)$ over $L$ by [univariate](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::univariate) and choose any irreducible factor.

Let $\beta$ be its residue root, $b=[L(\beta):L]$. The unique absolute component through $(0,\beta)$ is fixed by the $b$-th power of Frobenius. Thus $r\mid b$ by [orbit](../1_arithmetic/1_model.md#1_arithmetic/1_model::lem::orbit). If $t\nmid b$ return a negative answer.

Over $L_b=L[\beta]$ lift the simple root to $Y=\phi(T)$ modulo $T^a$ with $a=h^2+1$. Find a nonzero polynomial $G$ of least total degree at most $h$ satisfying

$$
                         G(T,\phi(T))=0\bmod T^a .
$$

Take monomials in order of increasing total degree and use the first dependence. If $t\mid r$, the absolute component through this root is defined over $L_b$, of degree $d/r\le h$. It supplies a relation and divides every relation by [contact](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::contact) with local degree one. Thus $G$ recovers the component up to scaling.

Require such a relation, with positive $Y$ degree equal to its total degree, and make it monic. Put $u=d/\deg G$ and require an integer with $t\mid u\mid b$. Use $G(0,Y)$ in [verify](1_norm.md#5_absolute/1_norm::prop::verify) with these $u,b$. Return a negative answer if any requirement or verification fails. On success return $u$ and the recovered factor in the original coordinates. Indeed $t\mid r$ implies that $u=r$ and all tests pass, whereas any successful norm test proves $t\mid u\mid r$.

For costs, $a=O(n^{1/5})$. To form $S(T,\beta+Z)\bmod (T^a,Z^a)$ use only the first $a$ coefficients in $T$. Apply [expansion](../1_arithmetic/5_expansion.md#1_arithmetic/5_expansion::lem::expansion) to each in the $Y$ variable at the selected point. This costs $\widetilde O(a(d+ba))$ bits. The table suffices because $\phi-\beta$ has zero constant term.

At each order substitute the current series in the table by Horner evaluation and correct the next coefficient using the nonzero $S_Y(0,\beta)$. This uses at most $\widetilde O(ba^3)$ bits for all orders. Ordinary elimination and generating the monomial columns of the $a$ by $O(a)$ matrix also fit this cost. Since $b\le n$, the seed verification and coordinate changes dominate the bound. $\blacksquare$
