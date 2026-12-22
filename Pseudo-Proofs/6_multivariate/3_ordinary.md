---
namespace: 6_multivariate/3_ordinary
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/3_fields.md
  - ../3_ordinary/5_factorization.md
  - ../3_ordinary/6_tightness.md
  - 1_tables.md
  - 2_planes.md
---

# Ordinary multivariate factorization

Use the multivariate bit convention<sup>[dense](1_tables.md#6_multivariate/1_tables::def::dense)</sup>. We extract one base $p$ digit of the multiplicities on a line. A nonconstant remaining $p$-th power has a root of degree at most $1/p$ times the current degree.

---

<a id="6_multivariate/3_ordinary::lem::roots"></a>`lem::roots` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [6_multivariate/2_planes::def::section](2_planes.md#6_multivariate/2_planes::def::section)

**Lemma (Taking roots in a long power basis).**
Suppose $L$ is given in one power basis over $\mathbb F_p$. After one preprocessing cost of $\widetilde O(\ell^2)$ bits, a nonconstant $p$-th power of total degree at most $h\le d$ over $L$ admits extraction of its polynomial $p$-th root in $\widetilde O(\ell B_r(h))$ bits.

**Proof.**

Write $L=\mathbb F_p[z]$ with $[L:\mathbb F_p]=k$ and $z$ the power basis generator. In the prime field the coefficient map is the identity. Otherwise precompute $u=z^{p^{k-1}}$ by $k-1$ successive $p$-th powers. This takes $O(k\log p)$ field operations by binary powering, hence $\widetilde O(\ell^2)$ bits by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic). We have $u^p=z$.

For a coefficient $f(z)$ with $\deg f<k$, group terms by their exponents modulo $p$ to write

$$
 f(Z)=\sum_{0\le j<p}Z^j f_j(Z^p),\qquad
 f(z)^{1/p}=\sum_{0\le j<p}u^j f_j(z).
$$

The second identity follows by raising to $p$ and using prime field coefficients. Form each $f_j(z)$ directly in the supplied basis. Horner evaluation takes $\widetilde O(p\ell)$ bits per root.

Scan the input once and divide the supported exponents by $p$. Nonconstancy implies $p\le h$, and there are at most $B_r(\lfloor h/p\rfloor)$ coefficients to extract. The first factor of the binomial product in [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes) gives

$$
p B_r(\lfloor h/p\rfloor)\le
\frac{p(\lfloor h/p\rfloor+1)}{h+1} B_r(h)\le 2B_r(h).
$$

This proves the bound independently of the prime. $\blacksquare$

---

<a id="6_multivariate/3_ordinary::lem::layer"></a>`lem::layer` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [6_multivariate/2_planes::def::section](2_planes.md#6_multivariate/2_planes::def::section)

**Lemma (One layer of multiplicities).**
Over a work field $L$ of size $q>(3d+2)^{1000}$ in a single prime field power basis, let $F$ be normalized of total degree $1\le h\le d$. With the preprocessing of [roots](#6_multivariate/3_ordinary::lem::roots), one can compute a factorization

$$
       F=U^p\prod_i H_i^{j_i},
       \qquad 1\le j_i<p,\qquad \deg U\le\lfloor h/p\rfloor
$$

where the $H_i$ are distinct normalized irreducibles over $L$ and $U$ is normalized. The Las Vegas expected bit time is

$$
       \widetilde O\bigl(\ell B_r(h)+h\ell^2\bigr).
$$

**Proof.**

1. **Trial.**
   First check if all nonzero terms have exponent vectors divisible by $p$. In this case take the root by [roots](#6_multivariate/3_ordinary::lem::roots) and return the empty list of $H_i$. Otherwise draw a [section](2_planes.md#6_multivariate/2_planes::def::section). Repeat from a fresh section on any failure below.

   Require full degree in $Y$ and write $S$ for the transformed $F$ made monic in $Y$. Require $(S_Y)_0\ne0$ and perform the test in [derivative](2_planes.md#6_multivariate/2_planes::lem::derivative). Set $R=S/\gcd(S,S_Y)$. Its line restriction is squarefree. Factor $R(\eta x,Y)$ by the bivariate theorem<sup>[main](../3_ordinary/5_factorization.md#3_ordinary/5_factorization::thm::main)</sup> over $L$ and apply [recovery](2_planes.md#6_multivariate/2_planes::lem::recovery) to $R$.

   Read the digits $j_i$ and form the quotient by [multiplicities](2_planes.md#6_multivariate/2_planes::lem::multiplicities). Require a $p$-th power. If the quotient is constant it equals one by monicity. Otherwise extract its root by [roots](#6_multivariate/3_ordinary::lem::roots). Undo the coordinate change on this root and on each extracted irreducible and normalize in the original coordinates. All polynomial operations so far give the desired identity up to a scalar. The leading coefficient of a product is the product of its leading coefficients in lexicographic order, so the scalar is one.

2. **Probability of acceptance.**
   Apply [good](2_planes.md#6_multivariate/2_planes::lem::good) to the product of the distinct normalized irreducible factors of $F$ in its original coordinates. On its good event every factor has nonzero $Y$ derivative, and all factors restrict on the line to pairwise coprime squarefree polynomials of full degree. At least one multiplicity is prime to $p$, by the initial test.

   In $S_0$ every root then has exactly the multiplicity of its original factor. Consequently $(S_0)'\ne0$ and the gcd with the derivative restricts to the univariate gcd, by the order calculation in [multiplicities](2_planes.md#6_multivariate/2_planes::lem::multiplicities). This guarantees success of the gcd lift. Moreover $R$ is the product of precisely the factors with multiplicities prime to $p$. Their restrictions to the plane stay irreducible, so recovery and the final power test both succeed.

   The good event has probability bounded below by a positive constant. This follows from the degree bounds in [good](2_planes.md#6_multivariate/2_planes::lem::good) and $q>(3d+2)^{1000}$. The analysis uses a fixed product of factors before the random choice and requires no test for geometric irreducibility.

3. **Cost.**
   Sampling the $O(r)$ parameters takes $\widetilde O(\ell r)$ expected bits by rejection from binary intervals, with $r<B_r(h)$. The plane input has degree at most $h$. The bivariate call takes $\widetilde O(\ell h^2+h\ell^2)$ expected bits for every such input. All table operations in a trial take $\widetilde O(\ell B_r(h))$ expected bits by the cited lemmas, [coordinates](1_tables.md#6_multivariate/1_tables::lem::coordinates) and [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes). Here the factor degrees plus the root degree sum to at most $h$. Since $h^2=O(B_r(h))$, the constant expected number of trials gives the bound. $\blacksquare$

---

<a id="6_multivariate/3_ordinary::cor::ordinary"></a>`cor::ordinary` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [1_arithmetic/1_model::def::ordinary](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary)

**Corollary (Ordinary factorization over arbitrary finite fields).**
For $r\ge3$, a total degree $d$ polynomial over $K$ in the dense input model admits ordinary factorization, including the leading coefficient and all multiplicities, in Las Vegas expected bit time

$$
\widetilde O\biggl(M\binom{d+r}{r}+dM^2\biggr).
$$

The bound is uniform in the number of variables and in the field length $M=\lceil\log_2|K|\rceil$.

**Proof.**

1. **Work field.**
   Store the leading coefficient and normalize $F$. Apply [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling) with its coprimality parameter one to obtain $L$ as in [section](2_planes.md#6_multivariate/2_planes::def::section). Its length is $\ell=\widetilde O(M)$. If $K$ already satisfies the size bound, use its supplied representation. Otherwise both field lengths and $[L:K]$ are polylogarithmic in $d+2$, so the maps between the given and working coordinates cost polylogarithmic time per coefficient. Construction and the preprocessing in [roots](#6_multivariate/3_ordinary::lem::roots) cost $\widetilde O(M^2)$ expected bits.

2. **Recursion.**
   Apply [layer](#6_multivariate/3_ordinary::lem::layer) over $L$ and recurse only on its accepted nonconstant root $U$. Multiply the returned multiplicities by $p$ and add the extracted digits on equal factors, taking the digit zero on absent factors. At each descent the degree decreases by a factor of at least two. The sum of the degrees is at most $2d$ and the number of layers is at most $1+\log_2 d$. Summation gives the claimed bound over $L$.

   Lists of normalized coefficients can be sorted separately by degree and compared lexicographically. At each layer the total length is bounded by [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes), so sorting adds only logarithmic factors.

3. **Descent.**
   If $L=K$ the result is already in the requested representation. Otherwise apply the coefficient $|K|$-power map once to each normalized factor, and match these images to the list by sorting. In this case the power map costs only polylogarithmic time per coefficient. Multiplicities agree along the cycles by uniqueness of factorization. Each cycle product is defined over $K$ and irreducible there, since a proper factor over $K$ would select a nonempty proper invariant subset of that cycle.

   Form the products in $L$ and read off their $K$ coordinates. The degree sums in the product trees are at most $d$ per depth, so [grid](1_tables.md#6_multivariate/1_tables::lem::grid) and [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes) give the bound. Reattach the original leading coefficient. $\blacksquare$

---

<a id="6_multivariate/3_ordinary::cor::tight"></a>`cor::tight` << [6_multivariate/1_tables::def::dense](1_tables.md#6_multivariate/1_tables::def::dense), [3_ordinary/6_tightness::def::bits](../3_ordinary/6_tightness.md#3_ordinary/6_tightness::def::bits), [3_ordinary/6_tightness::def::univariate](../3_ordinary/6_tightness.md#3_ordinary/6_tightness::def::univariate)

**Corollary (Dependence on the coefficient length).**
For $r\ge3$ the worst-case expected cost of ordinary factorization is at least $\Omega(M B_r(d))$ for $d\ge1$. Given a univariate subroutine, an upper bound is

$$
                   \widetilde O\big(M B_r(d)+U_K(3d)\big).
$$

In particular the unconditional bound in [ordinary](#6_multivariate/3_ordinary::cor::ordinary) is tight up to logarithmic factors whenever $dM\le B_r(d)$.

**Proof.**
For $d=1,2$ fix the coefficient of $X_1^d$ to one and vary the other $B_r(d)-1$ coefficients. The complete answer recovers all of them, giving the bound by counting binary strings. For $d\ge3$ the lower bound follows from [reading](../3_ordinary/6_tightness.md#3_ordinary/6_tightness::prop::reading) since $B_r(d)\ge\binom{d+2}{2}$ and complete factorization decides irreducibility. If $|K|\le(3d+2)^{1000}$ then $M=O(\log(d+2))$ and [ordinary](#6_multivariate/3_ordinary::cor::ordinary) suffices for the upper bound. Otherwise $L=K$. Delay root preparation in [roots](#6_multivariate/3_ordinary::lem::roots) until needed, then factor $W^p-z$ once as in [reduction](../3_ordinary/6_tightness.md#3_ordinary/6_tightness::prop::reduction). Its degree is at most $d$.

In each trial of [layer](#6_multivariate/3_ordinary::lem::layer) apply [reduction](../3_ordinary/6_tightness.md#3_ordinary/6_tightness::prop::reduction) to the plane input. Since $U_K$ is nondecreasing, this costs at most $\widetilde O(Md^2+U_K(3d))$ in expectation. All remaining work of the trial fits $\widetilde O(M B_r(d))$. The expected number of trials over all layers is $O(\log(d+2))$, proving the claim.

Conversely, pad a univariate input with zero coefficients in the other variables. As degrees add in each variable, every factor is univariate. By [sizes](1_tables.md#6_multivariate/1_tables::lem::sizes), writing and reading the padded tables costs $\widetilde O(MB_r(d))$ bits. $\blacksquare$
