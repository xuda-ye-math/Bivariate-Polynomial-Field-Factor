---
namespace: 2_geometry/3_cycles
imports:
  - 1_shear.md
  - 2_specialization.md
---

# Short cycles in a closed fiber

Let $L=\mathbb F_q$, $C=\overline L$, and let the squarefree input have total degree $d\ge 1$ before the cubic shear<sup>[shear](1_shear.md#2_geometry/1_shear::def::shear)</sup>. We keep all three coefficients of the shear in $L$. Only the value of $T$ is sampled in an extension.

---

<a id="2_geometry/3_cycles::def::fiber"></a>`def::fiber` << [2_geometry/1_shear::def::shear](1_shear.md#2_geometry/1_shear::def::shear)

**Definition (Factor counts).**
Assume $\deg_X F=d$ and $c_3\ne 0$. Fix an irreducible factor $H$ over $L$ of the input. Write $r$ for its number of geometric factors. The monic transforms of these factors are permuted transitively by the $q$-power map on coefficients. Indeed, a proper nonempty orbit would give a proper factor over $L$ by taking its product and undoing the shear. Index them as $P_i(T,Y)$ with $i$ modulo $r$, so the $q$-power map on coefficients sends $P_i$ to $P_{i+1}$.

Let $e\ge 1$ and $E=\mathbb F_{q^e}$. For $t\in E$, call the fiber regular if $S(t,Y)$ is squarefree. On a regular fiber let $N_k(t)$ count the monic irreducible factors over $E$ of degree $k$ of the transformed $H$ at $T=t$. Set $N_k(t)=0$ for every $k$ on all other fibers. We call $t$ of full degree if $[L(t):L]=e$.

---

<a id="2_geometry/3_cycles::lem::tuples"></a>`lem::tuples` << [2_geometry/1_shear::def::shear](1_shear.md#2_geometry/1_shear::def::shear), [2_geometry/2_specialization::def::good](2_specialization.md#2_geometry/2_specialization::def::good), [def::fiber](#2_geometry/3_cycles::def::fiber)

**Lemma (Ordered roots on a curve).**
Fix a good shear, an integer $k\ge 1$ and a sequence $i_0,\ldots,i_{k-1}$ of geometric factor indices. Over $C$, restrict $T$ to the open set where $S$ has distinct roots. Impose the equations

$$
P_{i_j}(T,y_j)=0\quad (0\le j<k),\qquad y_j\ne y_l\quad(j\ne l).
$$

The resulting space is empty if some index occurs more often than the degree in $Y$ of its factor. Otherwise it is a smooth irreducible curve whose smooth projective model has genus at most $(3d)^{2k}/2$.

**Proof.**

1. **Irreducibility.**
   Every factor is monic of constant degree in $Y$, and all root sets on the open set are disjoint. This proves the assertion about emptiness. In the remaining case, first impose just the equations. The coordinate algebra is free over the base coordinate ring, by successive division by monic polynomials in separate variables. It injects into its generic fiber, and this injection persists after inverting the differences of the roots.

   The generic algebra after these inversions splits over the splitting field into one copy of that field for each allowed ordered tuple. The full product of symmetric groups acts transitively on these tuples. In each root set a bijection between the two ordered selections extends to a permutation of the entire set. Thus the generic algebra is a field, since it is finite and separable and any idempotent would select an invariant subset of the tuples. The coordinate ring is a domain of transcendence degree one. The derivatives in the respective $y_j$ are nonzero everywhere, so the curve is smooth.

2. **A plane model.**
   Take a linear combination of $y_0,\ldots,y_{k-1}$ over $C$ that distinguishes all allowed tuples in the generic fiber. Each pair of distinct tuples excludes at most a proper linear subspace of the coefficient space over the infinite field $C$. This combination generates the function field over $C(T)$, as its distinct conjugates number the full degree $a$ of that extension. In particular

   $$
   a\le (3d)^k.
   $$

   Each root is integral over $C[T]$. At infinity each root divided by $T$ is integral over $C[1/T]$, since replacing $Y$ by $TY$ in its equation and dividing by $T$ to the degree of the equation leaves a monic equation over that ring. This uses [direction](1_shear.md#2_geometry/1_shear::lem::direction). Both assertions hold for the chosen linear combination and all its conjugates.

   In its monic minimal polynomial, the coefficient of degree $a-j$ belongs to $C[T]$ by integral closedness. Dividing that coefficient by $T^j$ gives an element of $C[1/T]$ by the same argument. Its original degree in $T$ is therefore at most $j$. The projective closure of this plane model has degree $a$.

   The plane arithmetic genus and the genus bound under normalization in [Curves](../references.md#references::ref::Curves) give geometric genus at most $(a-1)(a-2)/2$. The model has the function field of the tuple curve, so its smooth projective model has the same genus. This proves the bound. $\blacksquare$

---

<a id="2_geometry/3_cycles::lem::twist"></a>`lem::twist` << [2_geometry/1_shear::def::shear](1_shear.md#2_geometry/1_shear::def::shear), [2_geometry/2_specialization::def::good](2_specialization.md#2_geometry/2_specialization::def::good), [def::fiber](#2_geometry/3_cycles::def::fiber)

**Lemma (A prescribed Frobenius cycle).**
Fix a good shear and suppose $r\mid ek$. For a fixed starting index $i$, count all pairs of a regular $t\in E$ and an ordered tuple of distinct roots in $C$ satisfying

$$
P_{i+ej}(t,y_j)=0,\qquad y_j^{q^e}=y_{j+1}\qquad (j\bmod k).
$$

Their number is at most $q^e+1+(3d)^{2k}q^{e/2}$.

**Proof.**

All $P_{i+ej}$ have coefficients in $E'=\mathbb F_{q^{ek}}$ since $r\mid ek$. Choose an $E$-basis $a_0,\ldots,a_{k-1}$ of $E'$ and put

$$
y_j=\sum_{l=0}^{k-1}a_l^{q^{ej}}v_l\qquad (0\le j<k).
$$

This linear change is invertible over $E'$. For a power basis the matrix is Vandermonde on the distinct conjugates of a generator of the separable extension. Any other basis amounts to an invertible column change.

After substitution, the $k$ polynomial equations are the coefficient conjugates over $E$ of the first equation. In fact the $q^e$-power map takes $P_{i+ej}$ to $P_{i+e(j+1)}$ and each row of the substitution to the next. Write the first equation as $\sum_l a_l B_l(T,v)=0$ with $B_l$ over $E$.

By invertibility of the same matrix all conjugate equations over $C$ are equivalent to the equations $B_l=0$. The product of the squared root differences is invariant under this cyclic permutation, hence defined over $E$. The condition on the discriminant of $S$ is already over $L$.

This defines a curve over $E$ whenever the tuple space is nonempty. Its $E$-points give precisely the desired pairs. Indeed, $v_l\in E$ implies the cycle condition. Conversely, for a tuple satisfying the cycle condition, taking $q^e$ powers and undoing the cyclic row permutation gives the same linear system for the vectors $(v_l^{q^e})_l$ and $(v_l)_l$. Its solution is unique, so all $v_l$ lie in $E$.

Over $C$ this curve is isomorphic to the one in [tuples](#2_geometry/3_cycles::lem::tuples). Hence it is smooth and geometrically irreducible. Over the perfect field $E$ it embeds in its smooth projective model by taking the normalization of its projective closure<sup>[Curves](../references.md#references::ref::Curves)</sup>.

Normalization changes no point of the smooth open curve. The genus is at most $(3d)^{2k}/2$ by [tuples](#2_geometry/3_cycles::lem::tuples). The bound of [Weil](../references.md#references::ref::Weil) on the number of rational points of this model gives

$$
q^e+1+2gq^{e/2}\le q^e+1+(3d)^{2k}q^{e/2},
$$

where $g$ is its genus. The empty case contributes zero. $\blacksquare$

---

<a id="2_geometry/3_cycles::prop::cycles"></a>`prop::cycles` << [2_geometry/1_shear::def::shear](1_shear.md#2_geometry/1_shear::def::shear), [2_geometry/2_specialization::def::good](2_specialization.md#2_geometry/2_specialization::def::good), [def::fiber](#2_geometry/3_cycles::def::fiber)

**Proposition (Factor counts on a random fiber).**
The probability of a bad choice of coordinates or shear is $O(d^{15}/q)$. For each fixed good choice, all of the following bounds hold for every irreducible factor $H$ over $L$ with $r$ geometric factors and every $e\ge 1$.

1. For uniform $t\in E$ and every integer $k\ge 1$, the count $N_k(t)$ vanishes if $r\nmid ek$. Otherwise

   $$
   \mathbb E_t N_k(t)\le \frac r k\bigl(1+q^{-e}+(3d)^{2k}q^{-e/2}\bigr).
   $$

2. Restricting $t$ to uniform elements of full degree costs at most a factor of two in this upper bound. For statistics invariant under simultaneous conjugation, one may equivalently sample a uniform monic irreducible polynomial of degree $e$ over $L$ and take $t$ to be the residue of $T$ in its residue field. For full degree sampling the probability of an irregular fiber is at most $4(3d)^2/q^e$.

3. For every integer $b\ge 1$ with $(3d)^{2b}\le q^{e/2}$,

   $$
   \mathbb E_t\sum_{k=1}^b N_k(t)\le 3\gcd(r,e)(1+\log b).
   $$

   The constant $3$ may be replaced by $6$ for full degree sampling. In particular $q\ge (3d)^4$ suffices for all $b\le e$, including the sum over all $k\le e$.

**Proof.**

The bound on the common exceptional event for the coordinates and the shear follows from [group](2_specialization.md#2_geometry/2_specialization::prop::group). Fix a good choice throughout the three counts.

1. **Cycles of a given length.**
   Each irreducible factor of degree $k$ on a regular fiber gives exactly $k$ ordered tuples of distinct roots with $y_j^{q^e}=y_{j+1}$ cyclically, one for each initial root. Conversely, such a tuple is precisely one orbit of length $k$ with a chosen starting root. Its initial geometric factor index $i$ determines all later indices as $i+ej$ modulo $r$, since $t\in E$. Returning to the same root requires $r\mid ek$, because geometric factors are disjoint on this fiber.

   For each of the $r$ starting indices, [twist](#2_geometry/3_cycles::lem::twist) bounds the number of pairs of a fiber and an ordered tuple. Divide their total by $kq^e$ to obtain the expectation with irregular fibers counted as zero.

2. **Full degree.**
   Every element of smaller degree belongs to a subfield of size $q^j$ with $1\le j\le e/2$. For $e\ge 3$ the total number of such elements is at most

   $$
   \sum_{1\le j\le e/2}q^j\le 2q^{\lfloor e/2\rfloor}\le q^e/2.
   $$

   For $e=2$ the excluded set has size $q$, and for $e=1$ it is empty. Conditioning thus increases any nonnegative expectation by at most two. Each monic irreducible polynomial of degree $e$ accounts for exactly $e$ full degree elements, which are conjugate over $L$. All counts and the regularity test are constant on that orbit.

   The nonzero resultant of $S,S_Y$ in $Y$ has degree at most $(3d)(3d-1)$ by [resultant](1_shear.md#2_geometry/1_shear::lem::resultant). Its zero set contains all irregular fibers. Applying the root bound and the conditioning factor gives a probability at most $2(3d)(3d-1)/q^e$, which satisfies the stated bound.

3. **Summing short cycles.**
   Let $m=r/\gcd(r,e)$. Only $k=mj$ contribute. The parenthesis in part 1 is at most $3$ for $k\le b$, hence

   $$
   \mathbb E_t\sum_{k=1}^b N_k(t)
   \le 3\frac r m\sum_{1\le j\le b/m}\frac1j
   \le 3\gcd(r,e)(1+\log b).
   $$

   The sum is empty if $m>b$. The full degree estimate follows from part 2. $\blacksquare$

---

<a id="2_geometry/3_cycles::lem::divisors"></a>`lem::divisors`

**Lemma (Averaging the degree of a closed point).**
Write $\tau(r)$ for the number of positive divisors of $r$. For integers $u,r\ge 1$, if $e$ is a uniform integer in $[u,2u)$, then

$$
\mathbb E_e\gcd(r,e)\le 3\tau(r).
$$

For $1\le a\le u$, one may instead take $e=aj$, with $j$ uniform on the integers in $[\lceil u/a\rceil,2\lceil u/a\rceil)$. Then $u\le e<4u$ and the bound becomes $3a\tau(r)$. Uniformly for $1\le r\le d$ one has $\tau(r)=d^{o(1)}$.

**Proof.**

Only divisors less than $2u$ can divide the sampled $e$. At most $u/l+1$ integers of the interval are multiples of $l$. Consequently

$$
\mathbb E_e\gcd(r,e)
\le \sum_{\substack{l\mid r\\ l<2u}} l\,\Pr(l\mid e)
\le \sum_{\substack{l\mid r\\ l<2u}}(1+l/u)
\le 3\tau(r).
$$

For the second choice, $u\le a\lceil u/a\rceil$ and $2a\lceil u/a\rceil\le 2(u+a)\le 4u$. The inequality $\gcd(r,aj)\le a\gcd(r,j)$ gives the bound by applying the first estimate to $j$.

Fix $\epsilon>0$. For primes $l$ large enough and each integer $v\ge 0$ one has $v+1\le 2^v\le l^{\epsilon v}$. For each of the finitely many smaller primes the ratio $(v+1)/l^{\epsilon v}$ is bounded independently of $v$. Multiplying over primes gives $\tau(r)\le C_\epsilon r^\epsilon$ with a constant depending only on $\epsilon$. $\blacksquare$

---

<a id="2_geometry/3_cycles::cor::multiple"></a>`cor::multiple` << [2_geometry/1_shear::def::shear](1_shear.md#2_geometry/1_shear::def::shear), [2_geometry/2_specialization::def::good](2_specialization.md#2_geometry/2_specialization::def::good), [def::fiber](#2_geometry/3_cycles::def::fiber)

**Corollary (A prescribed divisor of the extension degree).**
Let the input be irreducible over $L$ and fix a good shear. Suppose $q\ge (3d)^4$. Put $u=\lceil d^{1/3}\rceil$ and fix $1\le a\le u$. Choose $e$ by the second rule of [divisors](#2_geometry/3_cycles::lem::divisors) and then a uniform $t$ of full degree $e$. Counting zero on irregular fibers, the expected total number of irreducible factors on the fiber over $\mathbb F_{q^e}$ is $O(d^{2/3})$, uniformly in $a$.

**Proof.**

Since $u\le e$, parts 2 and 3 of [cycles](#2_geometry/3_cycles::prop::cycles) and [divisors](#2_geometry/3_cycles::lem::divisors) bound the expected number of factors of degree at most $u$ by $18a\tau(r)(1+\log u)$. There are at most $3d/u$ factors of larger degree by the degree sum. As $r\le d$ and $a\le u$, the first bound is $d^{1/3+o(1)}$ or smaller, and the second is $O(d^{2/3})$. $\blacksquare$
