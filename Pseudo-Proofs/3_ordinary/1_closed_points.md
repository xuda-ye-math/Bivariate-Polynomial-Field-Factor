---
namespace: 3_ordinary/1_closed_points
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/3_fields.md
  - ../1_arithmetic/4_lifting.md
  - ../2_geometry/1_shear.md
  - ../2_geometry/2_specialization.md
  - ../2_geometry/3_cycles.md
---

# Small factors and the residual fiber

Let the squarefree input have total degree $n\ge1$ over $L=\mathbb F_q$, with $q>(3n+2)^{1000}$. Costs follow [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time). We choose the point to control both the cost of factoring the fiber and the number of local factors.

---

<a id="3_ordinary/1_closed_points::def::trial"></a>`def::trial` << [2_geometry/1_shear::def::shear](../2_geometry/1_shear.md#2_geometry/1_shear::def::shear), [1_arithmetic/4_lifting::def::fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber)

**Definition (One trial).**
Choose coordinates and a cubic shear as in [shear](../2_geometry/1_shear.md#2_geometry/1_shear::def::shear). Reject a zero direction, a loss of degree in $X$ or a zero cubic coefficient. Write $S$ for the monic transform of total degree and $Y$ degree $3n$ by [direction](../2_geometry/1_shear.md#2_geometry/1_shear::lem::direction). Put $b=\lceil n^{1/6}\rceil$. Choose $e$ independently of these coordinates.

* If $q\ge(3n)^{4b}$, take $e=1$.
* Otherwise draw $e$ uniformly from the integers in $[b,2b)$.

Draw a uniform monic irreducible $P\in L[T]$ of degree $e$. Write $\alpha=T\bmod P$, $E=L[\alpha]$. Reject an irregular fiber. Factor $S(\alpha,Y)$ over $E$. Call an irreducible factor of $S$ over $L$ small if its total degree is at most $b$.

---

<a id="3_ordinary/1_closed_points::lem::fiber"></a>`lem::fiber` << [def::trial](#3_ordinary/1_closed_points::def::trial), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Fiber cost).**
The trial through the univariate factorization takes expected bit time

$$
                  \widetilde O\big(n^2\log q+n(\log q)^2\big).
$$

The same bound holds for a regular linear fiber of a polynomial of degree at most $3n$, regardless of the rule selecting $e$.

**Proof.**
The coordinate changes use [coordinates](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::coordinates). For $e=1$ simply draw a uniform element of $L$ and use the given field basis. Regularity is a univariate gcd test. With $w=[L:\mathbb F_p]$, full factorization by [univariate](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::univariate) costs

$$
         \big(n^{1/2+o(1)}+w^{o(1)}+\log p\big)
                            \widetilde O(n\log q).
$$

This fits the claim since $w\le\log q$. In particular no matrix of side $w$ is built here.

If $e>1$, then $\log q=O(b\log(n+2))$ and $w=[E:\mathbb F_p]=O(b^2\log(n+2))$. The criterion in [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling) uses at most $e$ successive $q$-powers and $O(e)$ gcds for each of $O(e)$ expected monic candidates. The cost is $\widetilde O(e^3(\log q)^2)$ bits by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic).

Reduction modulo $P$ and the regularity test take $\widetilde O(n^2\log q)$ bits. To obtain a single prime field basis, test powers of a uniform element up to exponent $w-1$ for independence, express the next power, and convert the input and output coordinate vectors. By the full degree count in the sampling lemma, ordinary elimination and matrix-vector products cost

$$
              \widetilde O\big((w^3+nw^2)\log p\big)
                     \subseteq\widetilde O(n^2\log q).
$$

Use [univariate](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::univariate) at length $3n$ and absolute field degree $w$. Its cost is bounded by

$$
        \big(n^{1/2+o(1)}+w^{o(1)}+\log p\big)
                     \widetilde O(ne\log q)
              \subseteq\widetilde O(n^2\log q).
$$

The threshold can be compared by integer arithmetic on $O(b\log(n+2)+\log q)$ bits. $\blacksquare$

---

<a id="3_ordinary/1_closed_points::lem::relations"></a>`lem::relations` << [def::trial](#3_ordinary/1_closed_points::def::trial), [1_arithmetic/4_lifting::def::fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Recovery by low degree relations).**
At any regular fiber one can recover all small factors and exactly their local indices in expected $\widetilde O(n^2\log q)$ bits after factoring the fiber.

**Proof.**
Lift all local irreducibles to precision $C=P^a$ by [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift), with $a=1+\lfloor b^2/e\rfloor$. For each lift $J_i$ look for a nonzero relation of least total degree at most $b$ over $L$,

$$
             R\in L[T,Y],\qquad R=0\bmod (C,J_i).
$$

If $J_{i,0}$ belongs to a small factor $H$, then $H$ supplies a relation by uniqueness of lifting. For any relation not divisible by $H$, the resultant with $H$ is nonzero of degree at most $b^2$ by [contact](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::contact). It is a multiple of $C$, since modulo $C$ both polynomials have the common monic factor $J_i$ of positive degree. This contradicts $ae>b^2$. Every least degree relation for this index is therefore a scalar multiple of $H$.

Keep only relations with positive $Y$ degree equal to total degree and make them monic. Group indices returning the same polynomial $R$. Retain a group only if

$$
                 R(\alpha,Y)=\prod_{i\ \mathrm{in\ the\ group}} J_{i,0}.
$$

Discard a failed group on its own. Every small $H$ survives with exactly its own indices, since an index returning $H$ must divide its reduction. Different retained polynomials have disjoint fiber factors, hence are coprime by full $Y$ degree. Their degrees sum to at most $3n$. Form their product and take its gcd with $S$ by [gcd](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::gcd).

This gcd is exactly the product of the small factors. Indeed all of them occur and every irreducible divisor of a candidate has degree at most $b$. Any additional candidate is coprime to every small factor. Specialize the gcd and use a remainder tree to identify the retained groups belonging to it.

The gcd cannot be replaced by the fiber check alone. Over $\mathbb F_{5^{1001}}$ take the input $X$ and the shear $X=T+Y^3-Y$. Then $n=b=e=1$. At $P=T$ the three roots lift to $T,1+2T,4+2T$ modulo $T^2$. All three monic linear relations pass the fiber check. None divides $T+Y^3-Y$, which is monic and linear in $T$.

The matrix for $J_i$ has $ae\deg_Y J_i$ rows over $L$ and $O(b^2)$ columns. Generate monomials by multiplication in the quotient and reduce by the two monic polynomials. Process columns in order of increasing total degree until the first dependence. Since $ae=O(b^2)$, the total bit cost of construction and ordinary elimination is

$$
        \widetilde O\bigg(\sum_i ae\deg_Y J_i\,b^4\log q\bigg)
           =\widetilde O(nb^6\log q)=\widetilde O(n^2\log q).
$$

Sorting the candidate tables and testing all groups cost at most $\widetilde O(n(b^2+eb)\log q)$ bits. In the product tree of retained candidates the sum of degree squares at every depth is at most $(3n)^2$. The arithmetic and lift bounds finish the estimate. $\blacksquare$

---

<a id="3_ordinary/1_closed_points::prop::reduction"></a>`prop::reduction` << [def::trial](#3_ordinary/1_closed_points::def::trial), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Proposition (Few remaining local factors).**
A trial can reject, finish, or return all small factors, the residual monic polynomial of total and $Y$ degree at most $3n$, and its factored regular fiber at $P$. Require the residual number $s$ of local irreducibles to satisfy $s\le n^{6/7}$. The expected cost is $\widetilde O(n^2\log q+n(\log q)^2)$ bits. The rejection probability tends uniformly to zero as $n$ grows.

**Proof.**
Use [fiber](#3_ordinary/1_closed_points::lem::fiber), [relations](#3_ordinary/1_closed_points::lem::relations) and exact monic division. For the probability estimate alone, take good coordinates and shear as in [good](../2_geometry/2_specialization.md#2_geometry/2_specialization::def::good). By [cycles](../2_geometry/3_cycles.md#2_geometry/3_cycles::prop::cycles) the excluded probability is $O(n^{15}/q)$ and the irregular fiber probability at a good shear is at most $4(3n)^2/q^e$.

Count local factors on irregular fibers as zero. Both choices ensure $(3n)^{2b}\le q^{e/2}$. For any remaining irreducible factor with $r$ absolute components the expected number of local irreducibles of degree at most $b$ at fixed $e$ is bounded by $6\gcd(r,e)(1+\log b)$ by [cycles](../2_geometry/3_cycles.md#2_geometry/3_cycles::prop::cycles). For $e=1$ the gcd is one. For the random choice its expectation is $n^{o(1)}$ by [divisors](../2_geometry/3_cycles.md#2_geometry/3_cycles::lem::divisors).

There are at most $3n/b$ remaining global factors and at most $3n/b$ local factors of degree above $b$. Thus the expected count is at most $n^{5/6+o(1)}$. Markov's inequality bounds the additional rejection probability by $n^{-1/42+o(1)}$. The algorithm uses only the explicit algebraic tests and the cutoff on $s$. $\blacksquare$
