---
namespace: 5_absolute/2_trace_table
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - ../1_arithmetic/4_lifting.md
  - ../1_arithmetic/5_expansion.md
  - ../4_geometric/1_labels.md
  - ../4_geometric/2_projection.md
---

# Trace tables at a closed point

Use [labels](../4_geometric/1_labels.md#4_geometric/1_labels::def::labels) and [tables](../4_geometric/2_projection.md#4_geometric/2_projection::def::tables), over a small work field $L=\mathbb F_q$ as in [time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time). Put $\alpha=T\bmod P$ and $E=L[\alpha]$. Thus $m_C=ae$ and $16d\le m_C\le32d$.

---

<a id="5_absolute/2_trace_table::lem::table"></a>`lem::table` << [4_geometric/2_projection::def::tables](../4_geometric/2_projection.md#4_geometric/2_projection::def::tables), [4_geometric/1_labels::def::numerator](../4_geometric/1_labels.md#4_geometric/1_labels::def::numerator), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (All entries of one table).**
With the lifts and a normal basis of $L_t/L$ given, the trace table for one $Q$ costs

$$
            \widetilde O\big(m_C d+ e^\omega+s^2 e^{\omega-1}\big)
$$

bits.

**Proof.**
Work separately in each of the four coordinates over $L$ of the auxiliary field. Compute the $s$ local traces $z_i\in L[T]/C$ of the corresponding input by [trace](../1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::trace). Take their representatives. Set

$$
     Z_i(x)=z_i(\alpha+x)\bigg(\frac{P(\alpha+x)}x\bigg)^{-a}
                          \pmod{x^a}.
$$

The factor inside parentheses has nonzero constant coefficient. Compute the expansions to lengths $a$ and $a+1$ by [expansion](../1_arithmetic/5_expansion.md#1_arithmetic/5_expansion::lem::expansion) and use series inversion and binary powering from [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic). This takes $\widetilde O(m_Cs)$ bits.

For a normal basis vector $b$ the desired entry is

$$
 [T^{-1-j}]\,\frac{\widehat b\,z_i}{C}
       =\operatorname{Tr}_{E/L}(b\,w_{ij}),\qquad
 w_{ij}=[x^{a-1}]\,\big((\alpha+x)^j Z_i(x)\big).
$$

Indeed the coefficient at $T^{-1}$ after multiplying by $T^j$ is the sum of the simple partial fraction coefficients over the roots of $P$. At $\alpha$ this coefficient is $b\,w_{ij}$ since the constant lift agrees with $b$ modulo $x^a$. The other terms are conjugate. Separability of $P$ suffices, even if $p$ divides $a$ or $e$.

For each $i$ compute the first $6s$ terms by

$$
    \sum_{j\ge0}w_{ij}X^j
        =\frac1{1-\alpha X}
            \sum_{k=0}^{a-1}([x^{a-1-k}]Z_i)
                      \bigg(\frac X{1-\alpha X}\bigg)^k .
$$

This follows by expanding $1/(1-(\alpha+x)X)$ in $x$. Keep only $k<6s$. For a sum of length $v$ with coefficients $c_k$ form $\sum_{k<v}c_k X^k(1-\alpha X)^{v-1-k}$ by splitting in halves. Multiply the lower half by the missing power of $1-\alpha X$ and the upper half by the missing power of $X$. Divide by $(1-\alpha X)^v$ as a series. For all $i$ this costs $\widetilde O(es^2+m_Cs)$ bits.

Write the $6s^2$ elements $w_{ij}$ as rows of length $e$. Multiply by the $e$ by $t$ matrix with entries $\operatorname{Tr}_{E/L}(\alpha^k b)$ for $0\le k<e$ and the $t$ basis vectors. Obtain a column by convolving the coefficients of $b$ with the first $2e$ power traces from $P'/P$ at infinity, using $\widetilde O(e)$ bits.

Pad successive blocks of $e$ rows to square products, since $t\le e$. By [matrices](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::matrices) this costs $\widetilde O(e^\omega+s^2e^{\omega-1})$ bits. This also covers $es^2$ and the table itself. $\blacksquare$

---

<a id="5_absolute/2_trace_table::lem::value"></a>`lem::value` << [4_geometric/1_labels::def::numerator](../4_geometric/1_labels.md#4_geometric/1_labels::def::numerator), [4_geometric/1_labels::def::labels](../4_geometric/1_labels.md#4_geometric/1_labels::def::labels), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Lemma (One vector).**
Given any $v\in W$ in normal coordinates one can compute $R_v$ in $\widetilde O(m_Cd+set)$ bits.

**Proof.**
For each coordinate $v_i$ take the inverse $q$-power on $L_t$ by cyclic shift. Express it in $E$ by the supplied normal basis matrix and take its representative in $L[T]$ of degree less than $e$. Raising this polynomial to the $q$-th power modulo $C$ gives $\widehat v_i$.

At each conjugate root its value is the prescribed one and all positive powers in the local expansion have exponent at least $q\ge a$. This costs $\widetilde O(et+m_C)$ bits per index by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic).

Start a product tree with pairs $(J_i,\widehat v_i(J_i)_Y)$. Combine $(A,B)$ and $(A',B')$ into $(AA',BA'+AB')$ modulo $C$. The second entry at the root is exactly $R_v$. The total $Y$ length at each depth is $O(d)$ so the tree costs $\widetilde O(m_Cd)$ bits. $\blacksquare$
