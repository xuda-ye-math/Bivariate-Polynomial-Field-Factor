# Factoring bivariate polynomials over finite fields

Let $F\in K[X,Y]$ be given by its dense table over a finite field in one power basis over the prime field. Let $d=\deg F\ge1$ and $M=\lceil\log_2\lvert K\rvert\rceil$. The [main theorem](3_ordinary/5_factorization.md#3_ordinary/5_factorization::thm::main) gives all irreducible factors over $K$, their multiplicities and the leading coefficient in Las Vegas expected bit time

$$
                  \boxed{\widetilde O\big(dM\max\{d,M\}\big)} .
$$

The parameters are independent. Over a [fixed prime field](3_ordinary/5_factorization.md#3_ordinary/5_factorization::cor::prime) this is $\widetilde O(d^2)$. For $d\ge3$ even a [one-bit irreducibility decision](3_ordinary/6_tightness.md#3_ordinary/6_tightness::prop::reading) requires $\Omega(d^2M)$ bits on some input. The upper bound matches this up to logarithmic factors for $M\le d$. For longer elements the [reduction to univariate factorization](3_ordinary/6_tightness.md#3_ordinary/6_tightness::prop::reduction) separates the extra cost. In [fixed characteristic](3_ordinary/6_tightness.md#3_ordinary/6_tightness::cor::extension), $\widetilde O(d^2M)$ still holds if the extension degree over the prime field grows at most polynomially in $d$. The reading argument gives no matching lower bound for the term $dM^2$.

The proof first reduces the number of local factors by a cubic change of coordinates and a count of short Frobenius cycles. It then constructs the recombination equations from traces. Random choices affect running time. Exact checks prevent an incorrect grouping from being returned.

## Further results

* [Ordinary factorization in more variables](6_multivariate/3_ordinary.md#6_multivariate/3_ordinary::cor::ordinary) takes $\widetilde O(M\binom{d+r}{r}+dM^2)$ expected bits for $r\ge3$ in the total degree format.
* [Bivariate](5_absolute/6_fields.md#5_absolute/6_fields::thm::absolute) and [multivariate](6_multivariate/5_absolute.md#6_multivariate/5_absolute::cor::absolute) absolute factorization give one representative per orbit, the least coefficient field and an explicit generator of the constant field. These results assume that $M$ is polylogarithmic in the number of coefficients and take quasi-linear expected bit time in that number.
* [All splitting types](7_extensions/2_factors.md#7_extensions/2_factors::cor::extensions) can be tabulated within the same small-field bound. A table contains an actual representative for every possible splitting of each ordinary factor.
* [Low-precision recombination](8_precision/3_probability.md#8_precision/3_probability::thm::critical) on a fixed regular line needs only $O(\sqrt r)$ orders for grouping with high probability under a random coefficient model with a fixed number of prescribed blocks. Here $r$ counts the local factors. This separate result uses no random choice of coordinates. [Numerical checks](8_precision/4_experiments.md) include the [code and data](../Codes/README.md).

For the [comparison with earlier bounds](3_ordinary/6_tightness.md#3_ordinary/6_tightness::rem::comparison), the classical univariate cost over a fixed field is $d^{3/2+o(1)}$ expected bit operations. The bivariate reduction by Hensel lifting and recombination gives a comparison bound of $\widetilde O(d^3)$ on each fixed input.

See [Section 1.2 of the paper](../Paper/sections/01-introduction.tex) for earlier bounds and [Section 8.4](../Paper/sections/08-factorization.tex) for a comparison using the same univariate factorization algorithm.

## Dependency Graph

Arrows point from prerequisites to their uses. The diagram omits transitive arrows. The file headers list all direct imports.

```mermaid
flowchart TD
    R["references.md"]
    A1["1.1_model.md"]
    A2["1.2_costs.md"]
    A3["1.3_fields.md"]
    A4["1.4_lifting.md"]
    A5["1.5_expansion.md"]
    B1["2.1_shear.md"]
    B2["2.2_specialization.md"]
    B3["2.3_cycles.md"]
    C1["3.1_closed_points.md"]
    C2["3.2_moments.md"]
    C3["3.3_kernel.md"]
    C4["3.4_squarefree.md"]
    C5["3.5_factorization.md"]
    C6["3.6_tightness.md"]
    D1["4.1_labels.md"]
    D2["4.2_projection.md"]
    D3["4.3_rank.md"]
    D4["4.4_kernel.md"]
    E1["5.1_norm.md"]
    E2["5.2_trace_table.md"]
    E3["5.3_small.md"]
    E4["5.4_large.md"]
    E5["5.5_orbits.md"]
    E6["5.6_fields.md"]
    F1["6.1_tables.md"]
    F2["6.2_planes.md"]
    F3["6.3_ordinary.md"]
    F4["6.4_norms.md"]
    F5["6.5_absolute.md"]
    G1["7.1_subfields.md"]
    G2["7.2_factors.md"]
    H1["8.1_tests.md"]
    H2["8.2_relations.md"]
    H3["8.3_probability.md"]
    H4["8.4_experiments.md"]
    A1 --> A2
    R --> A2
    A2 --> A3
    A2 --> A4
    A3 --> A5
    B1 --> B2
    B2 --> B3
    R --> B3
    A3 --> C1
    A4 --> C1
    B3 --> C1
    A4 --> C2
    C2 --> C3
    C1 --> C4
    C3 --> C4
    C4 --> C5
    C5 --> C6
    D1 --> D2
    D2 --> D3
    A2 --> D4
    D3 --> D4
    A3 --> E1
    A4 --> E1
    A4 --> E2
    A5 --> E2
    D2 --> E2
    B3 --> E3
    D4 --> E3
    E1 --> E3
    E2 --> E3
    C4 --> E4
    E3 --> E4
    C5 --> E5
    E4 --> E5
    E5 --> E6
    A4 --> F1
    B1 --> F2
    F1 --> F2
    C6 --> F3
    F2 --> F3
    F2 --> F4
    F3 --> F5
    F4 --> F5
    E1 --> G1
    F4 --> G1
    E6 --> G2
    F5 --> G2
    G1 --> G2
    A4 --> H1
    H1 --> H2
    H2 --> H3
    H3 --> H4
```

## File Overview

| Module | Role | Key tags |
|---|---|---|
| [references.md](references.md) | References | [`ref::OpenAI`](references.md#references::ref::OpenAI), [`ref::Univariate`](references.md#references::ref::Univariate), [`ref::Popov`](references.md#references::ref::Popov), [`ref::Kaltofen`](references.md#references::ref::Kaltofen) |
| [1_arithmetic/1_model.md](1_arithmetic/1_model.md) | Input, output and bit costs | [`def::input`](1_arithmetic/1_model.md#1_arithmetic/1_model::def::input), [`def::time`](1_arithmetic/1_model.md#1_arithmetic/1_model::def::time), [`def::ordinary`](1_arithmetic/1_model.md#1_arithmetic/1_model::def::ordinary), [`def::absolute`](1_arithmetic/1_model.md#1_arithmetic/1_model::def::absolute) |
| [1_arithmetic/2_costs.md](1_arithmetic/2_costs.md) | Arithmetic costs | [`cor::kernel`](1_arithmetic/2_costs.md#1_arithmetic/2_costs::cor::kernel), [`lem::arithmetic`](1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::arithmetic), [`lem::matrices`](1_arithmetic/2_costs.md#1_arithmetic/2_costs::lem::matrices) |
| [1_arithmetic/3_fields.md](1_arithmetic/3_fields.md) | Finite fields and closed points | [`lem::sampling`](1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::sampling), [`lem::univariate`](1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::univariate), [`lem::closed`](1_arithmetic/3_fields.md#1_arithmetic/3_fields::lem::closed) |
| [1_arithmetic/4_lifting.md](1_arithmetic/4_lifting.md) | Lifting over a closed point | [`lem::coordinates`](1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::coordinates), [`lem::lift`](1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::lift), [`lem::trace`](1_arithmetic/4_lifting.md#1_arithmetic/4_lifting::lem::trace) |
| [1_arithmetic/5_expansion.md](1_arithmetic/5_expansion.md) | Expansion at a closed point | [`cor::specialization`](1_arithmetic/5_expansion.md#1_arithmetic/5_expansion::cor::specialization), [`lem::expansion`](1_arithmetic/5_expansion.md#1_arithmetic/5_expansion::lem::expansion) |
| [2_geometry/1_shear.md](2_geometry/1_shear.md) | A cubic shear and a single transposition | [`lem::zeros`](2_geometry/1_shear.md#2_geometry/1_shear::lem::zeros), [`lem::direction`](2_geometry/1_shear.md#2_geometry/1_shear::lem::direction), [`lem::resultant`](2_geometry/1_shear.md#2_geometry/1_shear::lem::resultant) |
| [2_geometry/2_specialization.md](2_geometry/2_specialization.md) | Specializing the permutation group | [`prop::group`](2_geometry/2_specialization.md#2_geometry/2_specialization::prop::group), [`lem::generic`](2_geometry/2_specialization.md#2_geometry/2_specialization::lem::generic), [`lem::branch`](2_geometry/2_specialization.md#2_geometry/2_specialization::lem::branch) |
| [2_geometry/3_cycles.md](2_geometry/3_cycles.md) | Short cycles in a closed fiber | [`cor::multiple`](2_geometry/3_cycles.md#2_geometry/3_cycles::cor::multiple), [`prop::cycles`](2_geometry/3_cycles.md#2_geometry/3_cycles::prop::cycles), [`lem::tuples`](2_geometry/3_cycles.md#2_geometry/3_cycles::lem::tuples) |
| [3_ordinary/1_closed_points.md](3_ordinary/1_closed_points.md) | Small factors and the residual fiber | [`prop::reduction`](3_ordinary/1_closed_points.md#3_ordinary/1_closed_points::prop::reduction), [`lem::fiber`](3_ordinary/1_closed_points.md#3_ordinary/1_closed_points::lem::fiber), [`lem::relations`](3_ordinary/1_closed_points.md#3_ordinary/1_closed_points::lem::relations) |
| [3_ordinary/2_moments.md](3_ordinary/2_moments.md) | Linear tests on the local factors | [`lem::columns`](3_ordinary/2_moments.md#3_ordinary/2_moments::lem::columns), [`lem::denominator`](3_ordinary/2_moments.md#3_ordinary/2_moments::lem::denominator), [`lem::tangent`](3_ordinary/2_moments.md#3_ordinary/2_moments::lem::tangent) |
| [3_ordinary/3_kernel.md](3_ordinary/3_kernel.md) | The prime field kernel | [`prop::kernel`](3_ordinary/3_kernel.md#3_ordinary/3_kernel::prop::kernel), [`lem::transfer`](3_ordinary/3_kernel.md#3_ordinary/3_kernel::lem::transfer), [`lem::false`](3_ordinary/3_kernel.md#3_ordinary/3_kernel::lem::false) |
| [3_ordinary/4_squarefree.md](3_ordinary/4_squarefree.md) | Squarefree factorization | [`prop::squarefree`](3_ordinary/4_squarefree.md#3_ordinary/4_squarefree::prop::squarefree), [`lem::combine`](3_ordinary/4_squarefree.md#3_ordinary/4_squarefree::lem::combine), [`lem::line`](3_ordinary/4_squarefree.md#3_ordinary/4_squarefree::lem::line) |
| [3_ordinary/5_factorization.md](3_ordinary/5_factorization.md) | Ordinary factorization over a finite field | [`thm::main`](3_ordinary/5_factorization.md#3_ordinary/5_factorization::thm::main), [`cor::prime`](3_ordinary/5_factorization.md#3_ordinary/5_factorization::cor::prime), [`prop::digits`](3_ordinary/5_factorization.md#3_ordinary/5_factorization::prop::digits) |
| [3_ordinary/6_tightness.md](3_ordinary/6_tightness.md) | Tightness in the dense bit model | [`cor::tight`](3_ordinary/6_tightness.md#3_ordinary/6_tightness::cor::tight), [`cor::extension`](3_ordinary/6_tightness.md#3_ordinary/6_tightness::cor::extension), [`prop::reading`](3_ordinary/6_tightness.md#3_ordinary/6_tightness::prop::reading) |
| [4_geometric/1_labels.md](4_geometric/1_labels.md) | Labels on a closed fiber | [`lem::dimension`](4_geometric/1_labels.md#4_geometric/1_labels::lem::dimension), [`lem::extension`](4_geometric/1_labels.md#4_geometric/1_labels::lem::extension), [`lem::branches`](4_geometric/1_labels.md#4_geometric/1_labels::lem::branches) |
| [4_geometric/2_projection.md](4_geometric/2_projection.md) | Two systems of linear equations | [`lem::columns`](4_geometric/2_projection.md#4_geometric/2_projection::lem::columns), [`lem::denominator`](4_geometric/2_projection.md#4_geometric/2_projection::lem::denominator), [`lem::moments`](4_geometric/2_projection.md#4_geometric/2_projection::lem::moments) |
| [4_geometric/3_rank.md](4_geometric/3_rank.md) | Rank on the quotient by geometric labels | [`lem::obstruction`](4_geometric/3_rank.md#4_geometric/3_rank::lem::obstruction), [`lem::elimination`](4_geometric/3_rank.md#4_geometric/3_rank::lem::elimination), [`lem::minor`](4_geometric/3_rank.md#4_geometric/3_rank::lem::minor) |
| [4_geometric/4_kernel.md](4_geometric/4_kernel.md) | The kernel of the shifted equations | [`prop::kernel`](4_geometric/4_kernel.md#4_geometric/4_kernel::prop::kernel), [`lem::shifts`](4_geometric/4_kernel.md#4_geometric/4_kernel::lem::shifts), [`lem::assembly`](4_geometric/4_kernel.md#4_geometric/4_kernel::lem::assembly) |
| [5_absolute/1_norm.md](5_absolute/1_norm.md) | A certificate from one line | [`prop::verify`](5_absolute/1_norm.md#5_absolute/1_norm::prop::verify), [`lem::coordinates`](5_absolute/1_norm.md#5_absolute/1_norm::lem::coordinates), [`lem::norm`](5_absolute/1_norm.md#5_absolute/1_norm::lem::norm) |
| [5_absolute/2_trace_table.md](5_absolute/2_trace_table.md) | Trace tables at a closed point | [`lem::table`](5_absolute/2_trace_table.md#5_absolute/2_trace_table::lem::table), [`lem::value`](5_absolute/2_trace_table.md#5_absolute/2_trace_table::lem::value) |
| [5_absolute/3_small.md](5_absolute/3_small.md) | Testing smaller orbit divisors | [`prop::small`](5_absolute/3_small.md#5_absolute/3_small::prop::small), [`lem::shear`](5_absolute/3_small.md#5_absolute/3_small::lem::shear), [`lem::seed`](5_absolute/3_small.md#5_absolute/3_small::lem::seed) |
| [5_absolute/4_large.md](5_absolute/4_large.md) | Using a single local factor | [`prop::middle`](5_absolute/4_large.md#5_absolute/4_large::prop::middle), [`prop::large`](5_absolute/4_large.md#5_absolute/4_large::prop::large) |
| [5_absolute/5_orbits.md](5_absolute/5_orbits.md) | Recovering an orbit over the work field | [`prop::orbit`](5_absolute/5_orbits.md#5_absolute/5_orbits::prop::orbit), [`lem::direct`](5_absolute/5_orbits.md#5_absolute/5_orbits::lem::direct) |
| [5_absolute/6_fields.md](5_absolute/6_fields.md) | Absolute factors and the field of constants | [`thm::absolute`](5_absolute/6_fields.md#5_absolute/6_fields::thm::absolute), [`lem::constant`](5_absolute/6_fields.md#5_absolute/6_fields::lem::constant), [`def::constant`](5_absolute/6_fields.md#5_absolute/6_fields::def::constant) |
| [6_multivariate/1_tables.md](6_multivariate/1_tables.md) | Tables of bounded total degree | [`lem::sizes`](6_multivariate/1_tables.md#6_multivariate/1_tables::lem::sizes), [`lem::grid`](6_multivariate/1_tables.md#6_multivariate/1_tables::lem::grid), [`lem::coordinates`](6_multivariate/1_tables.md#6_multivariate/1_tables::lem::coordinates) |
| [6_multivariate/2_planes.md](6_multivariate/2_planes.md) | A plane section and its common line | [`lem::good`](6_multivariate/2_planes.md#6_multivariate/2_planes::lem::good), [`lem::recovery`](6_multivariate/2_planes.md#6_multivariate/2_planes::lem::recovery), [`lem::derivative`](6_multivariate/2_planes.md#6_multivariate/2_planes::lem::derivative) |
| [6_multivariate/3_ordinary.md](6_multivariate/3_ordinary.md) | Ordinary multivariate factorization | [`cor::ordinary`](6_multivariate/3_ordinary.md#6_multivariate/3_ordinary::cor::ordinary), [`cor::tight`](6_multivariate/3_ordinary.md#6_multivariate/3_ordinary::cor::tight), [`lem::roots`](6_multivariate/3_ordinary.md#6_multivariate/3_ordinary::lem::roots) |
| [6_multivariate/4_norms.md](6_multivariate/4_norms.md) | Computing a norm at closed points | [`lem::norm`](6_multivariate/4_norms.md#6_multivariate/4_norms::lem::norm), [`def::small`](6_multivariate/4_norms.md#6_multivariate/4_norms::def::small) |
| [6_multivariate/5_absolute.md](6_multivariate/5_absolute.md) | Absolute representatives and the constant field | [`cor::absolute`](6_multivariate/5_absolute.md#6_multivariate/5_absolute::cor::absolute), [`lem::plane`](6_multivariate/5_absolute.md#6_multivariate/5_absolute::lem::plane), [`lem::representative`](6_multivariate/5_absolute.md#6_multivariate/5_absolute::lem::representative) |
| [7_extensions/1_subfields.md](7_extensions/1_subfields.md) | A common system of subfields | [`lem::bases`](7_extensions/1_subfields.md#7_extensions/1_subfields::lem::bases), [`lem::arithmetic`](7_extensions/1_subfields.md#7_extensions/1_subfields::lem::arithmetic), [`lem::gcd`](7_extensions/1_subfields.md#7_extensions/1_subfields::lem::gcd) |
| [7_extensions/2_factors.md](7_extensions/2_factors.md) | All splitting types at once | [`cor::extensions`](7_extensions/2_factors.md#7_extensions/2_factors::cor::extensions), [`lem::labels`](7_extensions/2_factors.md#7_extensions/2_factors::lem::labels), [`lem::step`](7_extensions/2_factors.md#7_extensions/2_factors::lem::step) |
| [8_precision/1_tests.md](8_precision/1_tests.md) | Truncated power sums and two derivatives | [`def::rows`](8_precision/1_tests.md#8_precision/1_tests::def::rows), [`lem::grouping`](8_precision/1_tests.md#8_precision/1_tests::lem::grouping), [`prop::generic`](8_precision/1_tests.md#8_precision/1_tests::prop::generic) |
| [8_precision/2_relations.md](8_precision/2_relations.md) | Conditional rank and polynomial relations | [`as::sampling`](8_precision/2_relations.md#8_precision/2_relations::as::sampling), [`lem::layer`](8_precision/2_relations.md#8_precision/2_relations::lem::layer), [`lem::extension`](8_precision/2_relations.md#8_precision/2_relations::lem::extension) |
| [8_precision/3_probability.md](8_precision/3_probability.md) | Recovery at the critical precision | [`lem::moments`](8_precision/3_probability.md#8_precision/3_probability::lem::moments), [`thm::critical`](8_precision/3_probability.md#8_precision/3_probability::thm::critical), [`cor::precision`](8_precision/3_probability.md#8_precision/3_probability::cor::precision) |
| [8_precision/4_experiments.md](8_precision/4_experiments.md) | Numerical checks | [`def::protocol`](8_precision/4_experiments.md#8_precision/4_experiments::def::protocol), [`rem::fields`](8_precision/4_experiments.md#8_precision/4_experiments::rem::fields), [`rem::blocks`](8_precision/4_experiments.md#8_precision/4_experiments::rem::blocks) |

## Reading Order

For the main result read the first four entries, with the sources at hand as needed. The multivariate reduction can be read immediately after the ordinary factorization.

1. **References**  [references](references.md)
2. **Arithmetic**  [model](1_arithmetic/1_model.md) → [costs](1_arithmetic/2_costs.md) → [fields](1_arithmetic/3_fields.md) → [lifting](1_arithmetic/4_lifting.md) → [expansion](1_arithmetic/5_expansion.md)
3. **Geometry**  [shear](2_geometry/1_shear.md) → [specialization](2_geometry/2_specialization.md) → [cycles](2_geometry/3_cycles.md)
4. **Ordinary factors**  [closed points](3_ordinary/1_closed_points.md) → [moments](3_ordinary/2_moments.md) → [kernel](3_ordinary/3_kernel.md) → [squarefree](3_ordinary/4_squarefree.md) → [factorization](3_ordinary/5_factorization.md) → [tightness](3_ordinary/6_tightness.md)
5. **Geometric labels**  [labels](4_geometric/1_labels.md) → [projection](4_geometric/2_projection.md) → [rank](4_geometric/3_rank.md) → [kernel](4_geometric/4_kernel.md)
6. **Absolute factors**  [norm](5_absolute/1_norm.md) → [trace table](5_absolute/2_trace_table.md) → [small](5_absolute/3_small.md) → [large](5_absolute/4_large.md) → [orbits](5_absolute/5_orbits.md) → [fields](5_absolute/6_fields.md)
7. **More variables**  [tables](6_multivariate/1_tables.md) → [planes](6_multivariate/2_planes.md) → [ordinary](6_multivariate/3_ordinary.md) → [norms](6_multivariate/4_norms.md) → [absolute](6_multivariate/5_absolute.md)
8. **Extensions**  [subfields](7_extensions/1_subfields.md) → [factors](7_extensions/2_factors.md)
9. **Low precision**  [tests](8_precision/1_tests.md) → [relations](8_precision/2_relations.md) → [probability](8_precision/3_probability.md) → [experiments](8_precision/4_experiments.md)
