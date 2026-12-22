---
namespace: 3_ordinary/3_kernel
imports:
  - ../1_arithmetic/1_model.md
  - ../1_arithmetic/2_costs.md
  - 2_moments.md
---

# The prime field kernel

Use [labels](2_moments.md#3_ordinary/2_moments::def::labels) and the [first](2_moments.md#3_ordinary/2_moments::def::first) test, so $s\le d$ and $q>(d+2)^{100}$. We add equations only if $p\le3d^2$.

---

<a id="3_ordinary/3_kernel::def::second"></a>`def::second` << [3_ordinary/2_moments::def::labels](2_moments.md#3_ordinary/2_moments::def::labels)

**Definition (Second test).**
For $p\le3d^2$ take $m=6s$ independent uniform points $z_j$ of $L$, conditioned on being distinct and giving regular fibers. Put $Z=\prod_{j=1}^m(T-z_j)$. In each algebra $L[Y]/S(z_j,Y)$ choose an independent uniform $b_j$. With $\operatorname{Tr}$ the trace to $L$ and the derivative evaluated on that fiber, put

$$
 \mu_j(f)=\operatorname{Tr}(b_j f/S_Y),\qquad
 \nu_j(f)=\operatorname{Tr}(b_j^p f/S_Y).
$$

For $\mu$, interpolate $I\in L[T,Y]$ of $T$ degree below $m$ and $Y$ degree below $d$ satisfying

$$
        [Y^{d-1}]\,\big(I(z_j,Y) f(Y)\big)=Z'(z_j)\mu_j(f)
                  \quad(\deg f<d).
$$

This prescribes the coefficients in reverse order. Put $Q_\mu=[CI/Z]_{\ge0}$, the polynomial part at infinity in $T$. Define $A$ by the invertible system

$$
             \sum_{j=1}^m z_j^k (A v)_j=\pi_k(Q_\mu,v),
                    \qquad 0\le k<m .
$$

Use $\nu$ in the same way to obtain $A_1$. Impose

$$
                  (A_1-A^{[p]})v=0
$$

where $[p]$ denotes entrywise $p$-th power. All randomness is independent of the first test.

---

<a id="3_ordinary/3_kernel::lem::transfer"></a>`lem::transfer` << [def::second](#3_ordinary/3_kernel::def::second)

**Lemma (Effect of a denominator).**
Suppose $\Delta,W$ satisfy the congruence and degree conditions in [denominator](2_moments.md#3_ordinary/2_moments::lem::denominator). Then

$$
 \big(\Delta(z_j)(Av)_j-\mu_j(W(z_j,Y))\big)_j\in U,\qquad
 U=\ker (z_j^k)_{0\le k<m-\ell,\ 1\le j\le m},
 \qquad \dim_L U=\ell .
$$

The same holds with $A_1,\nu$ in place of $A,\mu$. Every true vector passes the second test.

**Proof.**
Take the linear combination of consecutive equations starting at $k$, using the coefficients of $\Delta$, for $0\le k<m-\ell$. The moment on the right becomes

$$
   [T^{-1}]\,\frac{[Y^{d-1}]\,(T^kQ_\mu W)}{C}.
$$

Here only a congruence modulo $C$ is needed. Since $CI-ZQ_\mu$ has $T$ degree below $m$, the Laurent expansion of $I/Z-Q_\mu/C$ starts at exponent at most $-m_C-1$. As $\deg_T(T^kW)<d+7s<m_C$, we can replace $Q_\mu/C$ by $I/Z$. Partial fractions at the simple roots of $Z$ give precisely $\sum_j z_j^k\mu_j(W(z_j,Y))$. This argument also works if $C$ and $Z$ have a common factor. Distinctness gives the dimension of $U$.

For a true vector use $\Delta=1$ and $W=R_v$ by [columns](2_moments.md#3_ordinary/2_moments::lem::columns). In every regular fiber $R_v/S_Y$ takes the group labels at the roots, so its $p$-th power equals itself. Trace commutes with $p$-th powers, by the sum over roots. Consequently $(A_1v)_j=(Av)_j^p$ and the entries of $v$ lie in $\mathbb F_p$. $\blacksquare$

---

<a id="3_ordinary/3_kernel::lem::false"></a>`lem::false` << [def::second](#3_ordinary/3_kernel::def::second), [3_ordinary/2_moments::def::first](2_moments.md#3_ordinary/2_moments::def::first)

**Lemma (False labels).**
For $p\le3d^2$ and a fixed false vector for which the first map has deficient rank, the probability of passing the second test is at most

$$
                      2q^{2s-m}(1+6pd)^m .
$$

**Proof.**
Fix $\Delta,W$ as in [denominator](2_moments.md#3_ordinary/2_moments::lem::denominator), independently of all sampled points and trace multipliers. Put $V=\Delta S_Y$. In $L(T)[Y]/S$ the element $\rho=W/V$ is well defined since the regular fiber ensures separability.

If $\rho^p=\rho$, then in each field corresponding to an irreducible factor it belongs to $\mathbb F_p$, the full root set of $X^p-X$. By [columns](2_moments.md#3_ordinary/2_moments::lem::columns) it is regular with initial value $v_i$ on every local branch, since $\operatorname{ord}_P\Delta<a$. This would make the vector true.

Thus the remainder of $W^p-WV^{p-1}$ modulo $S$ is nonzero of total degree below $3pd$ by monic division. Outside the zeros of $\Delta$ and of one nonzero coefficient of this remainder, $\rho^p\ne\rho$ on any regular fiber. The excluded set has size at most $6pd$.

Fix the distinct regular points and put $\Lambda=\operatorname{diag}(\Delta(z_j))$. By [transfer](#3_ordinary/3_kernel::lem::transfer) we have

$$
 a_\mu=(\mu_j(W(z_j,Y)))_j,\qquad E_\mu=\Lambda Av-a_\mu\in U,\qquad
 a_\nu=(\nu_j(W(z_j,Y)))_j,\qquad E_\nu=\Lambda A_1v-a_\nu\in U.
$$

The second test gives $A_1v=(Av)^{[p]}$ since $v$ is over the prime field. Multiply the second error relation by $\Lambda^p$ and the entrywise $p$-th power of the first by $\Lambda$. Subtraction gives

$$
 \Lambda^p a_\nu-\Lambda a_\mu^{[p]}
   =-\Lambda^p E_\nu+\Lambda E_\mu^{[p]}
   \in\Lambda^p U+\Lambda U^{[p]} .
$$

This needs no division by $\Delta(z_j)$, even if it vanishes. This space is independent of the $b_j$ and has dimension at most $2\ell$. Here $U^{[p]}$ is an $L$-space by perfection. At an unexcluded point the entry on the left equals

$$
        \Delta(z_j)^{p+1}\operatorname{Tr}\big(b_j^p(\rho-\rho^p)\big)
$$

evaluated on the fiber. It is uniform in $L$ since Frobenius permutes the finite product of fields and the trace pairing is nondegenerate. The latter follows by splitting the separable algebra over an algebraic closure, where the pairing is the dot product. The entries at unexcluded points are independent.

If $u$ points are excluded the probability is at most $q^{2\ell-m+u}$ by projection to the other coordinates. Before conditioning, $\mathbb E q^u\le(1+6pd)^m$ by independence. Conditioning costs at most a factor two. Indeed the nonzero resultant of $S,S_Y$ has degree at most $d^2$, so collisions or irregular points have probability at most $(\binom m2+md^2)/q<1/2$. This gives the claim. $\blacksquare$

---

<a id="3_ordinary/3_kernel::prop::kernel"></a>`prop::kernel` << [def::second](#3_ordinary/3_kernel::def::second), [3_ordinary/2_moments::def::first](2_moments.md#3_ordinary/2_moments::def::first), [1_arithmetic/1_model::def::time](../1_arithmetic/1_model.md#1_arithmetic/1_model::def::time)

**Proposition (Recombination equations).**
The common kernel over $\mathbb F_p$ always contains the true space. With probability at least $3/4$ it is exactly that space. From the lifts one can obtain a basis in expected bit time

$$
                  \widetilde O\big((m_Cd+s^\omega)\log q\big).
$$

**Proof.**
Containment follows from [denominator](2_moments.md#3_ordinary/2_moments::lem::denominator) and [transfer](#3_ordinary/3_kernel::lem::transfer). For the full rank case sum over projective directions, since success is invariant under multiplication by a nonzero prime field scalar. The probability of any false direction of full rank passing the first test is at most

$$
         \frac{p^s-1}{(p-1)q^s}\le
         \min\bigg\{\frac1{p-1},\bigg(\frac pq\bigg)^s\bigg\}.
$$

This is at most $1/8$ for $p\ge 11$, and also for $p<11$ by the size of $q$. In large characteristic [tangent](2_moments.md#3_ordinary/2_moments::lem::tangent) handles every deficient direction. Otherwise, summing [false](#3_ordinary/3_kernel::lem::false) over at most $p^s$ vectors gives at most $2(p(1+6pd)^6/q^4)^s<1/8$ by $p\le3d^2$ and the stated size of $q$.

For costs, use [columns](2_moments.md#3_ordinary/2_moments::lem::columns) for the first test. When needed, evaluate the $Y$ coefficients of $S$ at all proposed points by [arithmetic](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic), test regularity and repeat the batch on failure.

The expected number of batches is at most two. At each point compute $S_Y^{-1}$ by extended gcd, and $b_j^p$ by $O(\log p)=O(\log(d+2))$ modular products. To tabulate a functional $\operatorname{Tr}(u f)$ on monomials, use

$$
     \operatorname{Tr}(u f)=[Y^{-1}]\,\frac{(u S_Y\bmod S) f}{S}
$$

on that fiber, by partial fractions. A single series division gives the $d$ values. Interpolation in $T$ and monic division give both test polynomials within $\widetilde O(m_Cd\log q)$ bits. Use [columns](2_moments.md#3_ordinary/2_moments::lem::columns) twice more. To invert the moment transformation for one column with moments $a_k$, take the polynomial part of $Z\sum_{k<m}a_k T^{-1-k}$. Its value at each $z_j$ divided by $Z'(z_j)$ gives the column entry by partial fractions. This and the entrywise powers fit the same cost.

Expand all rows in the supplied prime field basis of $L$. There are $O(s[L:\mathbb F_p])$ rows. Process blocks of $s$ rows, starting with the identity matrix as a basis of the current space. Multiply each block by that basis, compute the kernel on its columns, then update the basis by multiplication. Pad with zeros for products. If the current basis has $v<s$ columns, extend the block system to $s$ variables by zero columns and add $s-v$ equations fixing the new variables to zero.

It now has at most $2s$ rows. Use [kernel](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::cor::kernel) for the linear equations. By [matrices](../1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::matrices) these steps cost $\widetilde O(s^\omega\log p)$ bits per block. There are $O([L:\mathbb F_p])$ blocks. This proves the asserted uniform cost. $\blacksquare$
