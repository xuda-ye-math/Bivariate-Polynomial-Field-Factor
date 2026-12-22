---
namespace: 5_absolute/6_fields
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/3_fields.md
  - ../3_ordinary/5_factorization.md
  - 1_norm.md
  - 5_orbits.md
---

# Absolute factors and the field of constants

We return to the original coefficient field. This chapter concerns small fields in the sense of [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time). The ordinary factorization used here allows arbitrary fields.

---

<a id="5_absolute/6_fields::def::constant"></a>`def::constant` << [1_arithmetic/1_model::def::absolute](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::absolute)

**Definition (A constant given by a rational function).**
Let $H$ be a normalized irreducible factor over $K$, with chosen absolute factor $G$ over $K_r=K[\theta]$. The constant field of

$$
                   K(H)=\operatorname{Frac}(K[X,Y]/(H))
$$

is its subfield of elements algebraic over $K$. To specify a generator we give a fraction $A/B$ over $K$ with $H\nmid B$ whose image on $G$ equals $\theta$. When $r=1$ it suffices to record $K$.

---

<a id="5_absolute/6_fields::lem::constant"></a>`lem::constant` << [def::constant](#5_absolute/6_fields::def::constant), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (A weighted norm).**
Let $n=\deg H$. Given the output in [absolute](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::absolute) for $H$, one can obtain the generator in [constant](#5_absolute/6_fields::def::constant) with both polynomial degrees below $n$ in expected $\widetilde O(n^2)$ bits.

**Proof.**
Take a partial derivative $\partial$ with $\partial H\ne0$, possible since $K$ is perfect. Write $\gamma$ for coefficient Frobenius over $K$, and $G_j=\gamma^j G$. Form

$$
     \prod_{j=0}^{r-1}\big(G_j+\epsilon\gamma^j(\theta)\partial G_j\big)
                   =H+\epsilon A,\qquad \epsilon^2=0 .
$$

The coefficient $A$ belongs to $K[X,Y]$ by invariance and has degree less than $n$. Put $B=\partial H$. Modulo $G$, only the term differentiating $G$ survives in the linear coefficient, so $A=\theta B$ there. If $G$ divided $B$, all its conjugates would divide $B$, contradicting its degree and nonvanishing.

Restriction embeds $K(H)$ into $K_r(G)$ because a polynomial over $K$ divisible by $G$ is divisible by all the $G_j$. The only elements of the latter function field algebraic over $K$ are in $K_r$. Indeed absolute irreducibility makes the scalar extension of the coordinate ring from $K_r$ to an algebraic closure a domain.

The same holds for its fraction field after scalar extension, by localization. A larger finite separable constant field would give a product with zero divisors inside this domain upon scalar extension. Thus $A/B$, which maps to $\theta$, generates precisely the constant field.

For the cost take an auxiliary $L/K$ of degree prime to $n$ by [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling). The defining polynomial of $\theta$ stays irreducible of degree $r$ over $L$ since $r\mid n$.

The $|L|$-power map permutes the $r$ conjugates in one cycle, so [norm](1_norm.md#5_absolute/1_norm::lem::norm) over $L$ computes exactly the displayed product. Its coefficients descend by the supplied inverse inclusion. The product, input conversion and descent fit the bound. $\blacksquare$

---

<a id="5_absolute/6_fields::thm::absolute"></a>`thm::absolute` << [1_arithmetic/1_model::def::input](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time), [1_arithmetic/1_model::def::absolute](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::absolute), [def::constant](#5_absolute/6_fields::def::constant)

**Theorem (Absolute factorization over small fields).**
For a small finite field $K$ and dense input of total degree $d\ge1$, a uniform Las Vegas algorithm gives the ordinary factorization and one absolute factor per orbit, its least coefficient field and a constant field generator in expected $\widetilde O(d^2)$ bits. The output uses the supplied $K$ coordinates and one power basis over $K$ per orbit.

**Proof.**
Factor over $K$ by [main](../3_ordinary/5_factorization.md#3_ordinary/5_factorization::thm::main). For each normalized ordinary factor $H$ of degree $n$ choose $L/K$ of degree prime to $n$ as in [sampling](../1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling), using the original size parameter $d$ for the field size.

Let $r$ be the number of absolute factors over $K$. Since $r\mid n$, [orbit](../1_arithmetic/1_model.md#1_arithmetic/1_model::lem::orbit) shows that $H$ stays irreducible over $L$ and its absolute orbit length is unchanged.

Apply [orbit](5_orbits.md#5_absolute/5_orbits::prop::orbit). The coefficients of the returned representative generate the unique degree $r$ extension $K_r$ of $K$ in $L_r$. Indeed the normalized representative is one of the absolute factors over $K$ and its orbit there has length $r$.

Use [coordinates](1_norm.md#5_absolute/1_norm::lem::coordinates) with base $K$, ambient degree $b=r[L:K]$ and $u=r$. Its tower representation is provided by the work field and the power basis of $L_r/L$. The expected cost of preparing the field and converting the whole representative is

$$
          \widetilde O\big(b^2+br(n/r)^2\big)
                       \subseteq\widetilde O(n^2)
$$

since $[L:K]$ is polylogarithmic in the original degree plus two. Use [constant](#5_absolute/6_fields::lem::constant) on the result. The multiplicity on the orbit is that of $H$. Finally the degrees $n$ of the distinct ordinary factors sum to at most $d$, so the sum of their squares is at most $d^2$. $\blacksquare$
