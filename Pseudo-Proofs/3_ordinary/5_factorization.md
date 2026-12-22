---
namespace: 3_ordinary/5_factorization
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/3_fields.md
  - ../1_arithmetic/4_lifting.md
  - 4_squarefree.md
---

# Ordinary factorization over a finite field

We restore multiplicities and return to the input field. All time bounds count bits as in [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time).

---

<a id="3_ordinary/5_factorization::lem::root"></a>`lem::root` << [1_arithmetic/1_model::def::input](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Extracting a power).**
Let $L=\mathbb F_q$ have a single power basis over $\mathbb F_p$. For a nonconstant $p$-th power of total degree at most $n$ in $L[X,Y]$, its $p$-th root costs

$$
              \widetilde O\big((\log q)^2+(n^2/p)\log q\big)
$$

bits.

**Proof.**
If $L=\mathbb F_p$, the coefficient map is the identity. Otherwise write $L=\mathbb F_p[z]$ with the supplied basis, and let $k=[L:\mathbb F_p]$. Compute $w=z^{p^{k-1}}$ once by binary powering at cost $\widetilde O((\log q)^2)$ by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic). For a coefficient represented by $f(z)$, separate the exponents modulo $p$ to write

$$
       f(z)=\sum_{0\le j<p} z^j f_j(z^p),\qquad
       f(z)^{1/p}=\sum_{0\le j<p} w^j f_j(z).
$$

Each $f_j(z)$ is given directly by its coefficient list. Horner evaluation costs $\widetilde O(p\log q)$ bits. Divide the polynomial exponents by $p$ and take roots only on the resulting table. Nonconstancy implies $p\le n$, so there are $O((n/p)^2)$ coefficients. Scanning the original dense table if necessary costs $O(n^2\log q)$ bits. When extracting from a full table, access just the indicated positions by their exponents, as the input is known to be a power. $\blacksquare$

---

<a id="3_ordinary/5_factorization::prop::digits"></a>`prop::digits` << [1_arithmetic/1_model::def::ordinary](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Proposition (Arbitrary multiplicities).**
Over a work field of size $q>(3n+2)^{1000}$, ordinary factorization of a polynomial of degree $n\ge1$ takes expected bit time $\widetilde O(n^2\log q+n(\log q)^2)$.

**Proof.**
Retain the leading scalar separately and work with a normalized polynomial $F$. At each step compute

$$
         B=\gcd(F,F_X,F_Y),\qquad R=F/B
$$

using [gcd](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::gcd). If $H$ has multiplicity $m_H$ in $F$, the exponent in $B$ is $m_H-1$ when $p\nmid m_H$ and $m_H$ otherwise. In fact some partial derivative of $H$ is nonzero since $L$ is perfect, and any nonzero derivative has smaller degree than $H$. Differentiating the product gives the assertion. Thus $R$ is the squarefree product of all factors whose current multiplicity has a nonzero first digit in base $p$.

If $R$ is nonconstant, factor it by [squarefree](4_squarefree.md#3_ordinary/4_squarefree::prop::squarefree). Take new affine coordinates as in [line](4_squarefree.md#3_ordinary/4_squarefree::lem::line) for $R$. Transform all polynomials without changing their scalars. In these coordinates put $Q=F_Y/B$, a polynomial since the directional derivative is a linear combination of the original derivatives. For each $H\mid R$,

$$
                    Q\equiv m_H R_Y\pmod H .
$$

Indeed $Q=R F_Y/F$ and the logarithmic derivative is the sum of $m_H H_Y/H$ over distinct factors. Terms with $p\mid m_H$ vanish and all other terms except the one for $H$ acquire a factor $H$.

Compute $Q(0,Y)R_Y(0,Y)^{-1}\bmod R(0,Y)$ once and reduce it by a remainder tree modulo every $H(0,Y)$. All these divisors have positive degree and the inverse exists by regularity. The remainders are the prime field constants $j_H=m_H\bmod p$ with $1\le j_H<p$. The single power basis gives their integer representatives directly.

Back in the original coordinates divide out $\prod_{H\mid R}H^{j_H}$, taking an empty product for constant $R$. Because $\sum j_H\deg H\le n$, binary powering and product trees fit $\widetilde O(n^2\log q)$ bits by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic). The quotient is a normalized $p$-th power.

If nonconstant, apply [root](#3_ordinary/5_factorization::lem::root) and recurse, multiplying the returned multiplicities by $p$ and adding the saved digits at matching normalized factors. Sorting by degree and coefficient list fits the same table bound. The gcds, changes of variables and remainder trees also fit it. Degrees after taking roots decrease by at least a factor of two, so the claimed bound follows by summing the squarefree costs and these extra costs. $\blacksquare$

---

<a id="3_ordinary/5_factorization::thm::main"></a>`thm::main` << [1_arithmetic/1_model::def::input](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time), [1_arithmetic/1_model::def::ordinary](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary)

**Theorem (Bivariate factorization).**
Let $F\in K[X,Y]$ be given densely over a finite field $K$. Put
$d=\deg F\ge1$ and $M=\lceil\log_2|K|\rceil$. A uniform Las Vegas algorithm returns all irreducible factors over $K$, their multiplicities and the leading scalar in expected bit time

$$
                  \boxed{\widetilde O\big(dM\max\{d,M\}\big)} .
$$

**Proof.**
Use [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling) with $n=d$. It gives a work field $L=\mathbb F_q$ of degree prime to $d$ with $\log q=\widetilde O(M)$. Factor over $L$ by [digits](#3_ordinary/5_factorization::prop::digits). If $L=K$ no conversion is needed.

Otherwise both field presentations and the extension degree have polylogarithmic length in $d+2$. Apply $|K|$-power Frobenius to the coefficients of the normalized factors and match them by sorting. Within each orbit the multiplicity is constant. Its product is a normalized irreducible factor over $K$.

Indeed, a factorization of that product over $K$ would partition the orbit into proper invariant subsets, and every factor over $K$ is obtained this way by uniqueness of factorization over $L$. Compute the products by balanced trees and return their coefficients through the inverse inclusion. These operations, including the input conversion, take $\widetilde O(d^2)$ bits because the sum of degrees is at most $d$. Use the original leading scalar.

The total expected bit cost is $\widetilde O(d^2 M+dM^2)$. The sum is between $dM\max\{d,M\}$ and twice this quantity, for independent $d,M$. The procedure always certifies its output and has finite expected running time. $\blacksquare$

---

<a id="3_ordinary/5_factorization::cor::prime"></a>`cor::prime` << [1_arithmetic/1_model::def::input](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time), [1_arithmetic/1_model::def::ordinary](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary)

**Corollary (Prime fields).**
Over $\mathbb F_p$ the expected bit cost is $\widetilde O(d\log p\max\{d,\log p\})$. For fixed $p$ this is $\widetilde O(d^2)$, quasi-linear in the dense input length.

**Proof.**
Use $|K|=p$ in [main](#3_ordinary/5_factorization::thm::main). For a fixed prime the table has $\binom{d+2}{2}$ entries of bounded length. $\blacksquare$
