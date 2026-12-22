---
namespace: 1_arithmetic/3_fields
imports:
  - 1_model.md
  - 2_costs.md
---

# Finite fields and closed points

We write $L=\mathbb F_q$ for a work field and $L_e$ for its degree $e$ extension. All bit bounds use [time](1_model.md#1_arithmetic/1_model::def::time). A uniform integer in a specified interval can be sampled by drawing the requisite bits and rejecting the unused range. This takes fewer than two trials in expectation for an interval of positive length.

<a id="1_arithmetic/3_fields::lem::sampling"></a>`lem::sampling` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Work fields).**
For an input field $K$ and an integer $1\le n\le d+1$, one can construct $L/K$ with degree prime to $n$ and $q>(3d+2)^{1000}$ with $\log q=\widetilde O(M)$ in expected $\widetilde O(M)$ bits. Use $L=K$ whenever the size bound already holds. Otherwise $L$ is small. For small $K$ one may instead require $q>(p(3d+2)+2)^{1000}$. Use a single power basis over the prime field, retaining the inclusion of $K$ and the inverse on its image.

**Proof.**
In a degree $a$ extension of a field of size $Q$, the union of the proper intermediate fields has size at most $\sum_{i=1}^{\lfloor a/2\rfloor}Q^i$. This is at most $Q^a/2$ for $a\ge2$, as follows directly for $a=2,3$ and from the geometric sum for $a\ge4$.

Thus a uniform monic polynomial of degree $a$ is irreducible with probability at least $1/(2a)$ by counting full degree elements in orbits. Degree one needs no test. For any $a$ the criterion is divisibility of $X^{Q^a}-X$ by the polynomial and coprimality with $X^{Q^{a/l}}-X$ for all prime divisors $l$ of $a$. This follows from the distinct roots and their field degrees.

Testing the size bound takes $\widetilde O(M)$ bits. In the identity case use the supplied field representation without any change. Otherwise $\log |K|$ is polylogarithmic in $d+2$. Find a prime $l$ not dividing $n$ by trial division. A polylogarithmic search suffices. If all primes up to $2v$ divide $n$, the exponent of each prime $l$ in the central binomial coefficient is at most $\lfloor\log_l(2v)\rfloor$ by the factorial valuation formula. Hence

$$
       4^v/(2v+1)\le\binom{2v}{v}\le n^{\log_2(2v)} .
$$

This fails for $v$ a sufficiently large multiple of $\log^2(n+2)$. Take the least power of $l$ giving the desired field size as the extension degree. All basis lengths are polylogarithmic. Sample monic polynomials until the criterion holds.

For a single prime-field presentation draw elements until their powers up to one less than the absolute degree are independent. Express the next power in this basis. Ordinary elimination supplies both conversions and a left inverse for the inclusion. All these operations and the expected numbers of trials are polylogarithmic. $\blacksquare$

---

<a id="1_arithmetic/3_fields::lem::univariate"></a>`lem::univariate` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Univariate subroutines).**
Let the coefficient field have a single power basis of degree $w$ over $\mathbb F_p$. Given a squarefree univariate polynomial of degree $v$, all its irreducible factors of degrees at most $h$, $1\le h\le v$, can be found in expected bit time

$$
       \big(\sqrt h\,v^{o(1)}+w^{o(1)}+\log p\big)
                        \widetilde O(vw\log p).
$$

Irreducibility testing alone has the same bound with $\sqrt h$ replaced by one. The estimates include the case of a fixed small prime.

**Proof.**
These are the single power basis bounds of [Univariate](../references.md#references::ref::Univariate). The algorithms have zero error. Throughout, bounded arguments of a subpolynomial factor may be replaced by constants. $\blacksquare$

---

<a id="1_arithmetic/3_fields::lem::closed"></a>`lem::closed` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (A closed point with relative coordinates).**
Suppose $L$ is small. Draw a uniform monic irreducible $P\in L[T]$ of degree $e$, and write $\alpha=T\bmod P$ in $E=L[T]/P$. This costs $\widetilde O(e^3)$ expected bits. For $S(T,Y)$ of total degree at most $d$ the specialization $S(\alpha,Y)$ costs $\widetilde O(d(d+e))$ bits for $d\ge1$. In addition to the cost of [univariate](#1_arithmetic/3_fields::lem::univariate) one can pass this input and its factors of total degree at most $d$ between $E$ and a single prime-field power basis in

$$
                      \widetilde O(e^3+d e^{\omega-1})
$$

expected bits. Statistics invariant under simultaneous $q$-power conjugation can be averaged as for a uniform relative full degree element of $E$.

**Proof.**
The irreducibility criterion in [sampling](#1_arithmetic/3_fields::lem::sampling) takes at most $e$ successive $q$-powers of residues and $O(e)$ gcds at length $O(e)$. By [arithmetic](2_costs.md#1_arithmetic/2_costs::lem::arithmetic) each candidate costs $\widetilde O(e^2)$ bits and the mean number is at most $2e$. Each irreducible polynomial has exactly $e$ conjugate roots, which proves the distribution statement. Take remainders of the $Y$ coefficients modulo $P$ to form the specialization.

The absolute degree $w$ is $e$ times a polylogarithmic factor. Draw a power basis and invert its coordinate matrix as in [sampling](#1_arithmetic/3_fields::lem::sampling), using $\widetilde O(e^3)$ expected bits. Group the $O(d)$ input and output coordinate vectors in blocks of $w$ columns, padding the last block. The matrix products of [matrices](2_costs.md#1_arithmetic/2_costs::lem::matrices) take $\widetilde O((1+d/w)w^\omega)$ bits. $\blacksquare$

---

<a id="1_arithmetic/3_fields::lem::absolute_point"></a>`lem::absolute_point` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (A closed point in a single absolute basis).**
With $L$ small and presented over its prime field and $w=e[L:\mathbb F_p]$, one can instead sample a monic irreducible $P_0$ of degree $w$ over $\mathbb F_p$, take $E=\mathbb F_p[Z]/P_0$ and specify an embedding $L\to E$. The expected bit cost is $\widetilde O(e^{2+o(1)})$. For statistics invariant under $q$-power conjugation, $\alpha=Z\bmod P_0$ is distributed as a uniform element of $E$ of full absolute degree. Its relative degree is $e$.

**Proof.**
Apply the irreducibility test of [univariate](#1_arithmetic/3_fields::lem::univariate) to independent uniform monic candidates, first discarding those with a nontrivial gcd with their derivative. This extra gcd fits the testing bound. There are $O(w)$ trials in expectation by [sampling](#1_arithmetic/3_fields::lem::sampling). Factor the defining polynomial of $L$ in $E$ by the same univariate result, and take a uniformly chosen root as the image of its generator. Its degree over the prime field is polylogarithmic. This step costs $\widetilde O(e^{1+o(1)})$ bits.

In a fixed algebraic closure the $w$ roots of $P_0$ fall into $[L:\mathbb F_p]$ orbits of length $e$ over $L$. Every embedding of $L$ singles out exactly one orbit and all occur equally often. This proves the assertion. In both sampling procedures a bound on a nonnegative expectation for a uniform element of the full field increases by at most a factor two on conditioning. $\blacksquare$

---

<a id="1_arithmetic/3_fields::lem::normal"></a>`lem::normal` << [1_arithmetic/1_model::def::time](1_model.md#1_arithmetic/1_model::def::time)

**Lemma (Normal coordinates in a subfield).**
Suppose $L$ is small, $t\mid e$ and $q>2t$. In the relative presentation of $E=L_e$ one can obtain a normal basis of $L_t/L$, stored as $t$ columns of length $e$, in $\widetilde O(e^3)$ expected bits.

**Proof.**
Take the trace of a uniform element from $E$ to $L_t$ using successive $q$-powers. The trace is onto by separability, even when $p$ divides $e/t$. The result $b$ is uniform. Test independence over $L$ of $b,b^q,\ldots,b^{q^{t-1}}$ by elimination.

To bound the failure probability choose any abstract $L$ basis of $L_t$. The determinant of these columns is a polynomial of degree $t$ in the coordinates of $b$. It is nonzero because after scalar extension to an algebraic closure the algebra is a product of $t$ copies of that closure and the linear action of Frobenius is a cyclic permutation.

A coordinate idempotent then has independent translates. At most a fraction $t/q$ of the samples vanish by the polynomial root bound. The powers require $O(e)$ field exponentiations and the rank test costs $\widetilde O(e^3)$ bits. $\blacksquare$
