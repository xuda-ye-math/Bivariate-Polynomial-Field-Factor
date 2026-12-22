---
namespace: 5_absolute/3_small
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/3_fields.md
  - ../1_arithmetic/4_lifting.md
  - ../2_geometry/1_shear.md
  - ../2_geometry/2_specialization.md
  - ../2_geometry/3_cycles.md
  - ../4_geometric/1_labels.md
  - ../4_geometric/2_projection.md
  - ../4_geometric/4_kernel.md
  - 1_norm.md
  - 2_trace_table.md
---

# Testing smaller orbit divisors

We count bits as in [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time). The input to each test is an ordinary irreducible factor. Only the original degree of this factor enters the choice of ranges.

---

<a id="5_absolute/3_small::def::test"></a>`def::test` << [1_arithmetic/1_model::def::absolute](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::absolute), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Definition (Divisibility test).**
Let $H\in L[X,Y]$ be irreducible of total degree $n\ge1$, where $L=\mathbb F_q$ is small and $q>(3n+2)^{1000}$. Write $r$ for its number of absolute factors. For $t\mid n$ the test decides $t\mid r$. A positive answer also gives some $u$ with $t\mid u\mid r$ and an irreducible factor over $L_u$ of degree $n/u$ in a power basis over $L$. For $t=r$ this is an absolute factor. An attempt may request a restart. A completed answer must be exact.

---

<a id="5_absolute/3_small::lem::shear"></a>`lem::shear` << [def::test](#5_absolute/3_small::def::test), [2_geometry/1_shear::def::shear](../2_geometry/1_shear.md#2_geometry/1_shear::def::shear), [1_arithmetic/4_lifting::def::fiber](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::def::fiber)

**Lemma (Common preparation).**
Take a cubic shear as in [shear](../2_geometry/1_shear.md#2_geometry/1_shear::def::shear), checking the direction is nonzero, the full $X$ degree is retained and $c_3\ne0$. On failure restart. Scale the result $S$ to be monic of $Y$ degree $d=3n$ and put $h=d/t$. Take a closed point of degree $e$ divisible by $t$ and require regularity. If the fiber has an irreducible factor of degree above $h$, then $t\nmid r$.

An irreducible factor of $S$ of degree $h$ over $L_t$ suffices for a positive answer and can be returned to the original coordinates in $\widetilde O(n^2)$ bits.

**Proof.**
The coordinate change is an automorphism defined over $L$. Every factor retains full $X$ degree before the shear and its degree triples by [direction](../2_geometry/1_shear.md#2_geometry/1_shear::lem::direction). By [orbit](../1_arithmetic/1_model.md#1_arithmetic/1_model::lem::orbit), $t\mid r$ holds exactly when the factors over $L_t$ have degree $h$.

These factors are monic of full $Y$ degree, and $L_e$ contains $L_t$. Thus every irreducible on the fiber has degree at most $h$ if $t\mid r$. Inverse substitution and normalization for a single factor cost $\widetilde O(th^2)$ bits by [coordinates](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::coordinates). $\blacksquare$

---

<a id="5_absolute/3_small::lem::seed"></a>`lem::seed` << [def::test](#5_absolute/3_small::def::test), [4_geometric/1_labels::def::labels](../4_geometric/1_labels.md#4_geometric/1_labels::def::labels), [5_absolute/1_norm::def::seed](1_norm.md#5_absolute/1_norm::def::seed)

**Lemma (From a geometric label to one factor).**
In the setting of [shear](#5_absolute/3_small::lem::shear) with regular fiber at $P$, suppose $t\le e\le 2n^{3/5}$ and $s=\widetilde O(n^{3/5})$. With the local lifts and normal basis fixed, a vector in $W$ can be checked in expected $\widetilde O(n^2)$ bits. Acceptance gives a certified positive answer. If $t\mid r$, a uniform element of the true space $U$ is accepted with probability at least $1/2$.

**Proof.**
Write $\lambda=v_1\in L_t$ in $E=L_e$. Require degree exactly $t$ over $L$ and compute its minimal polynomial by [coordinates](1_norm.md#5_absolute/1_norm::lem::coordinates). Compute $R_v$ by [value](2_trace_table.md#5_absolute/2_trace_table::lem::value) and require total degree below $d$.

Take a regular ordinary fiber $T=c$ over $L$ by random evaluation and a gcd. Its expected cost is $\widetilde O(d^2)$ since the nonzero resultant with $S_Y$ has degree at most $d^2$ by [contact](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::contact). In $L[\lambda][Y]$ compute the monic gcd

$$
                  g=\gcd\big(S(c,Y),R_v(c,Y)-\lambda S_Y(c,Y)\big).
$$

Use [verify](1_norm.md#5_absolute/1_norm::prop::verify) on this seed with $u=t$. All these steps are covered by the bound, since $set=\widetilde O(n^{9/5})$, the gcd costs $\widetilde O(td)$ by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic) and the seed is already in the chosen basis. Every acceptance is valid by the norm test.

If $t\mid r$ and $v\in U$, the value $\lambda$ at the first index belongs to $L_t$ and is uniform there for a uniform $v$ by [dimension](../4_geometric/1_labels.md#4_geometric/1_labels::lem::dimension). With probability at least $1/2$ it has degree $t$ by [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling). In this event the successive component values run through its $t$ distinct conjugates periodically.

By [branches](../4_geometric/1_labels.md#4_geometric/1_labels::lem::branches), $R_v$ passes the degree check and its ratio to $S_Y$ on the ordinary fiber equals these values. Thus the gcd selects precisely the components in one orbit under the $t$-th power of Frobenius. Their product is an irreducible factor over $L_t$ by [orbit](../1_arithmetic/1_model.md#1_arithmetic/1_model::lem::orbit), so its seed passes. $\blacksquare$

---

<a id="5_absolute/3_small::prop::small"></a>`prop::small` << [def::test](#5_absolute/3_small::def::test), [4_geometric/2_projection::def::tables](../4_geometric/2_projection.md#4_geometric/2_projection::def::tables), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Proposition (Small divisors).**
For $t\le n^{3/5}$ an attempt at the divisibility test takes expected $\widetilde O(n^2)$ bits. For all sufficiently large $n$ its probability of a completed answer is bounded below by an absolute positive constant.

**Proof.**
Use [shear](#5_absolute/3_small::lem::shear) with

$$
      e=t\lceil n^{2/5}/t\rceil,\qquad
      n^{2/5}\le e\le 2n^{3/5}.
$$

Use the relative closed point of [closed](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::closed). Restart on an irregular fiber. Factor the fiber up to degree $h$ by [univariate](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::univariate). A nonconstant remaining quotient gives a negative answer by the preparation lemma. Otherwise let $s$ be the number of fiber factors. Restart if

$$
              s>(e+d/e)\lceil\log_2(n+2)\rceil^2.
$$

At a good shear in the sense of [good](../2_geometry/2_specialization.md#2_geometry/2_specialization::def::good), count zero on irregular fibers. By [cycles](../2_geometry/3_cycles.md#2_geometry/3_cycles::prop::cycles) with cutoff $e$ the expected number of local factors of degrees at most $e$ is $O(e\log(n+2))$.

At most $d/e$ others occur. Thus the cutoff costs probability $O(1/\log(n+2))$ by Markov's inequality. The bad shear and irregular fiber cost $O(n^{15}/q+d^2/q^e)$ in all. These estimates precede the test on the remaining quotient.

Lift at the precision in [labels](../4_geometric/1_labels.md#4_geometric/1_labels::def::labels) by [lift](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift), obtain a normal basis by [normal](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::normal) and construct the kernel by [kernel](../4_geometric/4_kernel.md#4_geometric/4_kernel::prop::kernel) with the three tables of [table](2_trace_table.md#5_absolute/2_trace_table::lem::table).

Its dimension is at least $\gcd(t,r)$ by [dimension](../4_geometric/1_labels.md#4_geometric/1_labels::lem::dimension). Return a negative answer if the dimension is below $t$ and restart if it exceeds $t$. In dimension $t$ sample a uniform vector of the computed kernel. Return a positive answer if [seed](#5_absolute/3_small::lem::seed) accepts it and restart otherwise.

No returned answer can be wrong. Conditional on the accepted shear and fiber data, the kernel is correct except with probability $O(d^4/q^3)$. With a correct kernel, a negative instance finishes directly and a positive instance finishes with probability at least $1/2$.

The coordinate changes cost $\widetilde O(n^2)$ bits. Closed point preparation, conversion and univariate work cost at most

$$
        \widetilde O\big(d^2+e^3+de^{\omega-1}
                              +de\sqrt h\,n^{o(1)}\big).
$$

Here $de\sqrt h=O(n^{19/10})$, since $e\le n^{2/5}+t$ and $h=3n/t$. Each term with a subpolynomial multiplier has a strict margin. The normal basis, lifts, tables and kernel cost

$$
       \widetilde O\big(d^2+e^3+e^\omega+s^2e^{\omega-1}+ts^\omega\big).
$$

Since $e,s,t=\widetilde O(n^{3/5})$ and $3(\omega+1)/5<2$, the total fits the claim. $\blacksquare$
