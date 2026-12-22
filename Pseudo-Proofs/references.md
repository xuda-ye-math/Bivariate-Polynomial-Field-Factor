---
namespace: references
imports: []
---

# References

Locations refer to the linked editions. The algorithms use the upper bound for matrix multiplication.

<a id="references::ref::OpenAI"></a>`ref::OpenAI`

OpenAI, [The matrix multiplication exponent is nine fourths](https://github.com/openai/math/tree/main/preprints/The-matrix-multiplication-exponent-is-nine-fourths-November-24-2026), November 24, 2026. [Th. 1.1 and Cor. 1.2](https://mathcommunity.github.io/oai-math-revised/papers/The-matrix-multiplication-exponent-is-nine-fourths-November-24-2026/paper.pdf#page=2) give the exponent and the asymptotic rank over every field. The [October upper bound](https://github.com/openai/math/tree/main/preprints/Matrix-Multiplication-Nine-Fourths-October-2-2026) is stated over the complex numbers.

---

<a id="references::ref::Amanov"></a>`ref::Amanov`

A. Amanov, M. van den Berg and J. Zuiddam, [Multiplying matrices via polynomials, exposition and barriers](https://arxiv.org/pdf/2610.30054#page=2), 2026. Th. 1.1 gives the upper bound over every field.

---

<a id="references::ref::Integers"></a>`ref::Integers`

D. Harvey and J. van der Hoeven, [Integer multiplication in time $O(n\log n)$](https://annals.math.princeton.edu/2021/193-2/p04), Annals of Mathematics 193 (2021), 563–617. Th. 1.1.

---

<a id="references::ref::Inversion"></a>`ref::Inversion`

R. Brent and P. Zimmermann, [Modern Computer Arithmetic](https://www.loria.fr/~zimmerma/mca/mca-cup-0.5.9.pdf#page=81), §§1.4, 1.6.2–1.6.3 and 2.5, fast integer division, extended gcd and modular inversion.

---

<a id="references::ref::Euclid"></a>`ref::Euclid`

J. von zur Gathen and J. Gerhard, [Modern Computer Algebra](https://www.cambridge.org/core/books/abs/modern-computer-algebra/fast-euclidean-algorithm/EAF4D564F51CC079A5F7E30D213AC12F), third edition, 2013. Chapter 11, fast extended Euclidean algorithm over a field.

---

<a id="references::ref::Popov"></a>`ref::Popov`

C.-P. Jeannerod, V. Neiger and G. Villard, [Fast computation of approximant bases in canonical form](https://arxiv.org/pdf/1801.04553#page=3). Problem 1 and Th. 1.1, including arbitrary shifts and orders with the sum of the orders at least proportional to the row count.

---

<a id="references::ref::KaltofenShoup"></a>`ref::KaltofenShoup`

E. Kaltofen and V. Shoup, [Subquadratic-time factoring of polynomials over finite fields](https://kaltofen.math.ncsu.edu/bibliography/98/KaSh98.pdf), Mathematics of Computation 67 (1998), 1179–1197. Th. 1 gives the expected operation bound for a fixed field.

---

<a id="references::ref::KedlayaUmans"></a>`ref::KedlayaUmans`

K. S. Kedlaya and C. Umans, [Fast polynomial factorization and modular composition](https://doi.org/10.1137/08073408X), SIAM Journal on Computing 40 (2011), 1767–1802. [Th. 8.6 in the manuscript of June 13, 2011](https://users.cms.caltech.edu/~umans/papers/KU08-final.pdf#page=31) gives the expected bit cost of univariate factorization.

---

<a id="references::ref::GaoLauder"></a>`ref::GaoLauder`

S. Gao and A. G. B. Lauder, [Hensel lifting and bivariate polynomial factorisation over finite fields](https://www.math.clemson.edu/~sgao/papers/hensel.pdf), Mathematics of Computation 71 (2002), 1663–1676. Th. 4.2 and Th. 6.3 analyze the average cost on specified uniform input distributions.

---

<a id="references::ref::Lecerf"></a>`ref::Lecerf`

G. Lecerf, [New recombination algorithms for bivariate polynomial factorization based on Hensel lifting](https://www.lix.polytechnique.fr/~lecerf/publications/Lecerf%3A2007%3Anrabpfbhl.pdf), Applicable Algebra in Engineering, Communication and Computing 21 (2010), 151–176. Th. 2 and Prop. 8 give the randomized reduction and its primitive separable case.

---

<a id="references::ref::Univariate"></a>`ref::Univariate`

J. van der Hoeven and G. Lecerf, [Univariate polynomial factorization over large finite fields](https://www.texmacs.org/joris/fffact/fffact.pdf#page=15). Section 5.1, Corollaries 5.1 and 5.2 for a single power basis over the prime field. Section 4, [Prop. 4.1](https://www.texmacs.org/joris/fffact/fffact.pdf#page=9) and [Th. 4.1](https://www.texmacs.org/joris/fffact/fffact.pdf#page=12) include the squarefree stage and multiplicities. The randomized cost convention is in the introduction.

---

<a id="references::ref::Curves"></a>`ref::Curves`

The Stacks Project, *Algebraic Curves*. [Th. 53.2.6](https://stacks.math.columbia.edu/tag/0BY1) and [Lem. 53.2.8](https://stacks.math.columbia.edu/tag/0BY3) on nonsingular projective models, [Lem. 53.9.3](https://stacks.math.columbia.edu/tag/0BYD) on the genus of a plane curve and [Lem. 53.18.5](https://stacks.math.columbia.edu/tag/0CE5) on the genus bound under normalization.

---

<a id="references::ref::Weil"></a>`ref::Weil`

R. Griffon, [The Riemann hypothesis for curves over finite fields](https://math.richardgriffon.me/CFF/ln/LecNotes_05.pdf#page=4), Chapter 5, §5.3, Cor. 5.7. The Hasse–Weil bound for a smooth projective geometrically irreducible curve is used over the field of the closed point.

---

<a id="references::ref::Kaltofen"></a>`ref::Kaltofen`

E. Kaltofen, [Effective Noether irreducibility forms and applications](https://kaltofen.math.ncsu.edu/bibliography/95/Ka95_jcss.pdf#page=21), Journal of Computer and System Sciences 50 (1995), 274–295. Lem. 4, Th. 5 and [Cor. 2](https://kaltofen.math.ncsu.edu/bibliography/95/Ka95_jcss.pdf#page=23), preservation of irreducibility under plane sections. [Th. 7](https://kaltofen.math.ncsu.edu/bibliography/95/Ka95_jcss.pdf#page=25) gives Noether forms of degree at most $12d^6$ in arbitrary characteristic.

---

<a id="references::ref::Grid"></a>`ref::Grid`

J. van der Hoeven and É. Schost, [Multi-point evaluation in higher dimensions](https://www.texmacs.org/joris/mmeval/mmeval.pdf#page=10). Th. 7 and §§6.2–6.3, evaluation and interpolation on lower sets.
