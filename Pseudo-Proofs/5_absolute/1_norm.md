---
namespace: 5_absolute/1_norm
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/3_fields.md
  - ../1_arithmetic/4_lifting.md
---

# A certificate from one line

Throughout this chapter we use small fields in the sense of [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time). Write $L=\mathbb F_q$ and $L_b$ for its degree $b$ extension. We first explain how to check a proposed factor using only its restriction to a line.

---

<a id="5_absolute/1_norm::lem::coordinates"></a>`lem::coordinates` << [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Coordinates in a subfield).**
Let $E=L_b$ be given in a power basis over $L$ or over the prime field, with a specified inclusion of $L$. One may also supply a fixed tower of power bases over the prime field and that inclusion. For $u\mid b$ one can construct $\theta$ of degree $u$ over $L$ in $E$ and its minimal polynomial in expected $\widetilde O(b^2)$ bits.

One may also use a given element, checking its degree. Testing membership of $z\in L_u$ for an input $z\in E$ and returning its coefficients in the powers of $\theta$ costs $\widetilde O(bu)$ bits per element.

**Proof.**
Sample by taking the trace to $L_u$ of a uniform element. The trace is onto by separability. Use successive $q$-powers to compute it and to list the conjugates of the result. Require an orbit of length $u$. The probability of success is at least $1/2$ by [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling).

Multiply the $u$ linear factors by a product tree. This costs $\widetilde O(b^2)$ bits by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic). To read elements known to lie in $L$, select independent rows of the inclusion matrix and invert the corresponding minor. It has polylogarithmic side length. This works also in a prime field presentation of $E$.

Membership is equivalent to $z^{q^u}=z$. Choose once an element $\eta\in E$ of trace one to $L_u$ by dividing a random element by its nonzero trace, repeating if zero. When $z\in L_u$ compute

$$
      a_j=\operatorname{Tr}_{E/L}(\eta z\theta^j)
          =\operatorname{Tr}_{L_u/L}(z\theta^j),\qquad 0\le j<u.
$$

A trace from $E$ to $L$ costs $\widetilde O(b)$ bits. In a relative power basis use the power traces obtained by expanding the logarithmic derivative of the defining polynomial at infinity, as in [trace](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::trace). Traces to the prime field in a fixed tower apply the rule successively to coefficient vectors at each level.

In an absolute power basis or a tower use the same rule for the trace to $\mathbb F_p$ after multiplying by each basis element of $L$. Trace transitivity and the inverse trace pairing of $L/\mathbb F_p$ recover the trace to $L$. This pairing is nonsingular by separability, and its dimension is polylogarithmic.

Write $f$ for the minimal polynomial of $\theta$. If $z=z_0(\theta)$ with $\deg z_0<u$, partial fractions over the conjugates give

$$
  z_0 f'\equiv
      \bigg[f(Z)\sum_{j<u}a_j Z^{-1-j}\bigg]_{\ge0}\pmod f .
$$

Indeed the Laurent coefficients on the right come from the sum of $z_0(\theta')/(Z-\theta')$ over the conjugates $\theta'$. Invert $f'$ modulo $f$ to recover $z_0$. The trace products and this final inversion fit the asserted bound. $\blacksquare$

---

<a id="5_absolute/1_norm::lem::norm"></a>`lem::norm` << [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Norm at shifted closed points).**
Suppose $d=uh$ with $u,h\ge1$, $q>(d+2)^6$, and $G\in L_u[T,Y]$ has total degree at most $h$. Given a power basis for $L_u/L$, one can compute

$$
                     \prod_{i=0}^{u-1}\sigma^i G
$$

in expected $\widetilde O(d^2)$ bits, where $\sigma$ raises coefficients to $q$ and fixes the variables. The bound also holds with coefficients in $L_u[\epsilon]/(\epsilon^2)$ if $\sigma$ fixes $\epsilon$.

**Proof.**
Let $L_u=L[\theta]$ with defining polynomial $f$. Draw $h+1$ independent shifts $c_j\in L$. Require the product of the polynomials $f(T-c_j)$ to be squarefree. Two coincide only if a difference of shifts is a difference between $\theta$ and one of its conjugates. The failure probability is at most $\binom{h+1}{2}u/q<1/2$. Translation, product and gcd are covered by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic).

Generate the $u$ conjugate coefficient tables by successive $q$-powers. For each conjugate, evaluate all its $Y$ coefficients at the same $h+1$ values $\theta+c_j$. The point is held fixed as the coefficients vary. For each point multiply the $u$ resulting polynomials in $Y$, of degree sum at most $d$. The power operations and all evaluations cost $\widetilde O(u^2h^2)$ bits and the products cost $\widetilde O(uhd)$ bits.

Each $Y$ coefficient of the norm lies in $L[T]$. Write its value at the $j$-th point as $R_j(\theta)$ in the given basis. Its residue modulo $f(T-c_j)$ is $R_j(T-c_j)$. These moduli have total degree $u(h+1)>d$. Recover the coefficient by Chinese remaindering in $\widetilde O(d)$ bits and repeat for all $Y$ coefficients. For dual numbers act on both coordinates separately, using the product rule for multiplication. All interpolation and divisions use the same monic polynomials over the field. $\blacksquare$

---

<a id="5_absolute/1_norm::def::seed"></a>`def::seed` << [1_arithmetic/4_lifting::def::fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber)

**Definition (Seed).**
Let $S\in L[T,Y]$ be irreducible over $L$, monic of total degree and $Y$ degree $d\ge1$, with $q>(d+2)^{40}$. Let $r$ be its number of absolute factors. For $u\mid d$ take a regular fiber $T=c$ with $c\in L$. A seed is a proposed monic factor $g(Y)\in L_u[Y]$ of $S(c,Y)$ of degree $d/u$.

---

<a id="5_absolute/1_norm::prop::verify"></a>`prop::verify` << [def::seed](#5_absolute/1_norm::def::seed), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Proposition (Verification and recovery).**
A seed can be tested and, on success, lifted to an irreducible factor of $S$ over $L_u$ of degree $d/u$ in expected $\widetilde O(d^2)$ bits. Success implies $u\mid r$. The restriction of any such factor passes. If $u\mid b\le d$ and the seed is given in $L_b$ in either presentation of [coordinates](#5_absolute/1_norm::lem::coordinates), the bound includes checking its field and converting it to $L_u$.

**Proof.**
Convert the $d/u+1$ coefficients if needed by [coordinates](#5_absolute/1_norm::lem::coordinates), at cost $\widetilde O(b^2+bd)$. Reject a wrong field, degree, leading coefficient or failed divisibility on the fiber. Put $h=d/u$. Translate $T$ by $c$ over $L$ and keep the first $h+1$ coefficients in that variable.

Lift $g$ and its coprime complement to this precision by [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift) over $L_u$, at cost $\widetilde O(ud(h+1))$ bits. Take the polynomial representative of the lifted factor and require total degree $h$. Test that its norm is the translated $S$ by [norm](#5_absolute/1_norm::lem::norm). Undo the translation on success.

Over $L_u$ the irreducible factors have degree $d/\gcd(u,r)$ by [orbit](../1_arithmetic/1_model.md#1_arithmetic/1_model::lem::orbit). The norm identity implies divisibility. Since $d/\gcd(u,r)\ge h$, the candidate must be irreducible with $\gcd(u,r)=u$. Conversely, an actual factor of this degree has exactly $u$ distinct conjugates, by the same orbit description. Its norm is $S$ and the prescribed precision recovers it uniquely. No assumption on the characteristic relative to $u$ is used. $\blacksquare$
