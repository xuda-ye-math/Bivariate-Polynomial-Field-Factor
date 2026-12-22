---
namespace: 3_ordinary/6_tightness
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/3_fields.md
  - 1_closed_points.md
  - 4_squarefree.md
  - 5_factorization.md
---

# Tightness in the dense bit model

We give a lower bound that also applies to a one-bit answer. We then separate the cost of the bivariate operations from the cost of factoring in one variable.

---

<a id="3_ordinary/6_tightness::def::bits"></a>`def::bits` << [1_arithmetic/1_model::def::input](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Definition (Reading the coefficient table).**
Allow $r\ge2$ variables and all monomials of total degree at most $d$. The supplied field description and the address of every coefficient may be known in advance. Store the coefficients as in [input](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), with no auxiliary index of the nonzero entries. Reading a block costs at least the number of bits read.

---

<a id="3_ordinary/6_tightness::prop::reading"></a>`prop::reading` << [def::bits](#3_ordinary/6_tightness::def::bits)

**Proposition (Irreducibility already requires reading a dense table).**
For $d\ge3$, deciding irreducibility over $K$ for squarefree inputs of degree $d$ needs at least

$$
                M\bigg(\binom{d+r}{r}-(d+1)\bigg)
$$

input bits on some fixed input, almost surely for any zero-error algorithm. The same bound holds for deciding absolute irreducibility, even with the promise of irreducibility over $K$. For algorithms terminating almost surely with error at most $\delta<1/2$ on each input the lower bound on the expected number of bits read is multiplied by $1-2\delta$.

**Proof.**
Write $X=X_1$. Choose a monic irreducible $P\in K[X]$ of degree $d-1$, which exists by the full degree count in [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling). Set

$$
                         F=(X-1)P(X).
$$

It has degree $d$, is squarefree and reducible, and has nonzero constant term. Its root at one is simple. Change one zero coefficient of a monomial containing a variable other than $X$. With the changed variable chosen as $Y$, the new polynomial has the form

$$
                  F+c\,A Y^j,\qquad c\in K^\times,\quad j\ge1,
$$

where $A$ is a monomial in the remaining variables. Over the polynomial ring in those variables with algebraically closed coefficients, $F$ and $A$ are coprime. The leading coefficient in $Y$ is not divisible by $X-1$, all intermediate coefficients are zero and $F$ is divisible by $X-1$ exactly once. Eisenstein's criterion at $X-1$ and Gauss's lemma give absolute irreducibility. The degree remains $d$.

For the promised absolute test start instead with a monic irreducible $F\in K[X]$ of degree $d$. It stays irreducible over $K$ on adjoining the other variables and splits over the algebraic closure. Take any root $\alpha$ of $F$. It is nonzero and simple. The same proof with $X-\alpha$ in place of $X-1$ makes every indicated perturbation absolutely irreducible. Thus both members of each pair meet the promise.

There are $\binom{d+r}{r}-(d+1)$ indicated coefficients. Every single bit in each zero coefficient can be changed to one while retaining a valid nonzero field element, since $2^j<p$ for $0\le j<\lceil\log_2 p\rceil$. There are $[K:\mathbb F_p]\lceil\log_2 p\rceil\ge M$ bits per coefficient.

For each such bit run the algorithm on the original and changed inputs with the same random bits. Until this input bit is read the two runs coincide. If it is never read and both runs terminate, their identical answer is incorrect on at least one input. Thus the original run reads that bit with probability at least $1-2\delta$. Sum over the bits. For zero error all these finitely many reads occur almost surely. $\blacksquare$

---

<a id="3_ordinary/6_tightness::cor::tight"></a>`cor::tight` << [def::bits](#3_ordinary/6_tightness::def::bits), [1_arithmetic/1_model::def::ordinary](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary)

**Corollary (Bivariate tightness).**
For ordinary bivariate factorization with $d\ge3$ the worst-case expected bit time is at least $\Omega(d^2M)$. For $M\le d$ the bound of [main](5_factorization.md#3_ordinary/5_factorization::thm::main) is tight up to logarithmic factors. The same holds if $M/d$ is bounded by a fixed power of $\log(d+M+2)$.

**Proof.**
On squarefree inputs an ordinary factorization decides irreducibility by the number of factors. Apply [reading](#3_ordinary/6_tightness::prop::reading) with $r=2$, for which the number of indicated coefficients is $d(d+1)/2$. The ratio of the upper bound to $d^2M$ is at most a polylogarithmic factor times $\max\{1,M/d\}$.

There is also a direct output argument for complete factorization in every positive degree. Fix the leading monomial $X^d$ with coefficient one. The remaining $\binom{d+2}{2}-1$ coefficients can be arbitrary. Two such inputs cannot have the same complete answer, since multiplication recovers the polynomial. Counting distinct binary strings gives a worst-case output length of $\Omega(d^2M)$ bits. $\blacksquare$

---

<a id="3_ordinary/6_tightness::rem::comparison"></a>`rem::comparison` << [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Remark (Earlier bounds).**
For degree $d$ univariate inputs over a fixed field, [KaltofenShoup](../references.md#references::ref::KaltofenShoup) give an expected $O(d^{1.815})$ field operations. The bit bound of [KedlayaUmans](../references.md#references::ref::KedlayaUmans) is

$$
       \big(d^{3/2+o(1)}+d^{1+o(1)}M\big) M^{1+o(1)}.
$$

At fixed $M$ this is $d^{3/2+o(1)}$, below the length of the bivariate table. The subpolynomial loss here need not be a power of a logarithm. For varying fields we use [Univariate](../references.md#references::ref::Univariate) to separate the dependence on the characteristic and the extension degree.

For bivariate inputs [GaoLauder](../references.md#references::ref::GaoLauder) analyze an average over polynomials. For example, for $\lvert K\rvert>4d^2$ they consider the uniform distribution on polynomials of total degree $d$ that are monic of degree $d$ in the first variable. With fast arithmetic the average number of field operations for one run, apart from univariate factorization, is nearly linear in the number of coefficients.

For each fixed bivariate input with positive partial degrees $d_X,d_Y$ and $\lvert K\rvert\ge10d_Xd_Y$, [Lecerf](../references.md#references::ref::Lecerf) gives a reduction to univariate factorizations of degree sum at most $d_X+d_Y$. Apart from sampling, a trial costs $\widetilde O([K:\mathbb F_p]\,(d_Xd_Y)^{3/2})$ prime field operations. Failure is detected and has probability at most one half.

To compare bit costs for arbitrary $d,M$, keep the working field, multiplicities and descent of [main](5_factorization.md#3_ordinary/5_factorization::thm::main). At each squarefree layer of degree $n$ take a [regular line](4_squarefree.md#3_ordinary/4_squarefree::lem::line). The polynomial is then monic and separable in the chosen variable. Handle a univariate layer directly. Otherwise the primitive separable case of [Lecerf](../references.md#references::ref::Lecerf) costs $\widetilde O([L:\mathbb F_p]n^3)$ prime field operations, sampling and one univariate factorization through degree $n$ per trial.

Use the whole working field as the sampling set. Its size gives a bounded expected number of trials. To draw a uniform subset of the requested size, draw independent elements and repeat the batch on collisions. There are $O(n^2)$ sampled elements per trial. Since $q>(3n+2)^{1000}$, sampling and sorting cost $\widetilde O(n^2\log q)$ bits in expectation.

By [univariate](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::univariate) the fiber costs $\widetilde O(n^2\log q+n(\log q)^2)$ bits. Summing over decreasing layer degrees gives the comparison bound $\widetilde O(d^3 M+dM^2)$, including root extraction. The new bound replaces the term $d^3M$ by $d^2M$.

---

<a id="3_ordinary/6_tightness::def::univariate"></a>`def::univariate` << [1_arithmetic/1_model::def::input](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Definition (Univariate subroutine).**
Let $U_K(v)$ bound the worst-case expected bit time of a supplied Las Vegas algorithm for complete univariate factorization over the given $K$, including multiplicities, in degrees at most $v$. We may take $U_K$ nondecreasing.

---

<a id="3_ordinary/6_tightness::prop::reduction"></a>`prop::reduction` << [def::univariate](#3_ordinary/6_tightness::def::univariate), [1_arithmetic/1_model::def::ordinary](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary)

**Proposition (Dependence on the univariate problem).**
Ordinary bivariate factorization can be done in expected bit time

$$
                   \widetilde O\big(d^2M+U_K(3d)\big).
$$

Conversely, complete univariate factorization through degree $d$ reduces to one call to ordinary bivariate factorization through degree $d$ with $\widetilde O(d^2M)$ extra bit operations.

**Proof.**
If $|K|\le(3d+2)^{1000}$ or $|K|<(3d)^{4\lceil d^{1/6}\rceil}$, then $M=O(d^{1/6}\log(d+2))$. The bound of [main](5_factorization.md#3_ordinary/5_factorization::thm::main) alone is $\widetilde O(d^2 M)$ in this case.

Otherwise the algorithm takes $L=K$ and $e=1$ in [trial](1_closed_points.md#3_ordinary/1_closed_points::def::trial) at every degree $n\le d$. The other choice of the squarefree algorithm in [squarefree](4_squarefree.md#3_ordinary/4_squarefree::prop::squarefree) also uses a linear fiber. No field change is needed. Use the supplied subroutine for each univariate factorization, of degree at most $3d$. All other work of a squarefree layer costs expected $\widetilde O(n^2M)$ bits by [relations](1_closed_points.md#3_ordinary/1_closed_points::lem::relations) and [combine](4_squarefree.md#3_ordinary/4_squarefree::lem::combine). There are a bounded expected number of attempts per layer and $O(\log(d+2))$ layers by [digits](5_factorization.md#3_ordinary/5_factorization::prop::digits).

The only other quadratic dependence on the element length in that proof is preparation for [root](5_factorization.md#3_ordinary/5_factorization::lem::root). For a prime field no preparation is necessary. In a proper extension, wait until a nonconstant $p$-th power needs to be extracted. Then $p\le d$. For the given power basis generator $z$, factor the univariate polynomial $W^p-z$ by the supplied subroutine. Its unique distinct factor is $W-z^{1/p}$ because $K$ is perfect. Keep the resulting root for every subsequent extraction.

Including this call the expected number of univariate factorizations is $O(\log(d+2))$, all through degree $3d$. The coefficient work of the root lemma now costs only $\widetilde O(n^2M)$ bits per layer. This gives the forward reduction.

In the other direction regard any $f(X)$ as independent of $Y$ and fill the dense input table. Degrees in $Y$ add, so every factor also has $Y$ degree zero. Read the univariate factors and multiplicities directly. The sum of the degrees bounds the cost of scanning all output tables by $\widetilde O(d^2M)$. $\blacksquare$

---

<a id="3_ordinary/6_tightness::cor::extension"></a>`cor::extension` << [def::univariate](#3_ordinary/6_tightness::def::univariate), [1_arithmetic/1_model::def::ordinary](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary)

**Corollary (Long extensions).**
For $K=\mathbb F_{p^k}$ the ordinary bivariate bound can be refined to

$$
              \widetilde O\big(dM(d+k^{o(1)}+\log p)\big).
$$

For instance, if $p$ is fixed and $k$ is bounded by any fixed power of $d+2$, this is $\widetilde O(d^2M)$ even when $M$ exceeds $d$. For fixed $p$ and arbitrary $k$ the bound is $(d^2 M)^{1+o(1)}$.

**Proof.**
Use [Univariate](../references.md#references::ref::Univariate) for all irreducible factors through the full input degree $v$. Its bound includes squarefree decomposition, so it applies to arbitrary nonzero univariate inputs. In particular it applies to $W^p-z$ in [reduction](#3_ordinary/6_tightness::prop::reduction). At $v\le 3d$ it gives

$$
       U_K(3d)\le
           \big(d^{1/2+o(1)}+k^{o(1)}+\log p\big)\widetilde O(dM).
$$

Indeed one may use nondecreasing upper envelopes for the subpolynomial factors. The first term in parentheses is $O(d)$. Substitution gives the claim. If $k\le(d+2)^C$ for fixed $C$, then $k^{o(1)}=O(d)$. In general $k\le M$, so for fixed $p$ the ratio to $d^2 M$ is at most $(d^2 M)^{o(1)}$. The latter estimate alone gives no polylogarithmic bound on that ratio. $\blacksquare$
