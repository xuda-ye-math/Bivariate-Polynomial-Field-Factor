# Low-precision recombination

This directory contains the numerical experiments for [Appendix C](../Paper/appendices/c-precision.tex) and the [modular proofs](../Pseudo-Proofs/8_precision/4_experiments.md). The programs use the C++20 and Python 3.10+ standard libraries on Linux. They run independently of the research prototypes. No external polynomial library or Python package is required.

## Reproduce the results

Run these commands from `Codes/`. To check the archived counts, timings and exceptional input without resampling, run

~~~sh
python3 -B verify.py
~~~

Use `--data-only` to skip the C++ check of the exceptional input. When the paper is present, the check also compares all plot coordinates and table rows with [the LaTeX data](../Paper/appendices/c-data.tex). To regenerate this fragment from the archived tables, run

~~~sh
python3 -B paper.py > ../Paper/appendices/c-data.tex
~~~

To repeat all 114,432 draws, time the two methods, compare every rank to the archive and build new tables, run

~~~sh
python3 -B run.py all --jobs 4
python3 -B verify.py --replay replay
python3 -B summarize.py replay
~~~

The default output directory is `replay/`. The program uses `CXX` if set and otherwise `c++`. It compiles temporary executables with `-std=c++20 -O3 -march=native -Wall -Wextra`. The following commands separate parallel probability measurements from serial timings. The CPU index can be adjusted to an available logical CPU.

~~~sh
python3 -B run.py profile --jobs 9
taskset -c 4 python3 -B run.py time
~~~

For a run without timings use `python3 -B summarize.py replay --without-times`. A replay compares the decompressed records. Timings vary even when the ranks agree.

## Inputs and tests

[run.py](run.py) lists the batches, seeds, sizes and precision limits. [lift.hpp](lift.hpp) constructs the monic irreducibles in order of degree and then by the integer obtained by evaluating the coefficient digits at $p$. A division test uses all earlier irreducibles up to half the current degree. Factor number $i$, starting at zero, belongs to block $i\bmod s$.

For a block of degree $h$, the monic fiber is fixed. Draw coefficients of $T^tY^i$ in increasing order of $i$ and then $t$, with $1\le t<m_{\max}$ and $t+i\le h$. Each batch initializes `std::mt19937_64` with the listed seed. Reject words below $2^{64}\bmod p$ and reduce the rest modulo $p$. This samples the visible part of the random coefficient model. There is no conditioning on irreducibility.

[experiment.cpp](experiment.cpp) multiplies the blocks, then gives the product and individual fiber factors to a balanced tree. At each node it lifts the two children one order at a time. [tests.hpp](tests.hpp) divides each logarithmic derivative numerator by the reversed lift and eliminates successive rows over the prime field. Both methods use the same input whenever the fiber and block assignment agree within a panel. The algorithm has no access to the prescribed partition.

The program checks the block indicators on every row and compares the computed groups with the prescribed partition whenever the target rank is reached. The first draw of every batch also checks the lifted products at every node, the mixed derivative identity and the partition at all precisions. [summarize.py](summarize.py) verifies the design, rank increments and timing controls.

## Archived measurements

[ranks.csv.gz](results/ranks.csv.gz) contains one row per draw. The two space-separated lists give the ranks at all precisions from 3 through `m_max`. Here `h` is the least block degree and `order` is the order of $f(T,0)$ truncated at `m_max`. The rank target is $r-s$. Repeated precisions on the same draw are paired observations. Each recovery is a statement about the prescribed grouping, before any exact reconstruction.

| Data | Design | Quantity |
| --- | --- | --- |
| [sizes.csv](results/sizes.csv) | 63 binary fibers, one block, 256 draws each | Median first recovery and the first precision with enough rows. Censored draws count as later than the final order. |
| [fields.csv](results/fields.csv) | Five primes, one block, 8,192 draws per distinct fiber | Recovery when the test has exactly $r-1$ rows at $m=12$. The methods share the draws for 17 and 101. |
| [blocks.csv](results/blocks.csv) | The same 91 binary local factors, $s=1,2,4,7$, 8,192 draws each | Recovery at the first precision with $r-s$ or more rows and one order later. |
| [rule.csv](results/rule.csv) | Same draws as the preceding row | Counts with the rule based only on $r$, including paired outcomes. |
| [exceptions.csv](results/exceptions.csv) | Misses of that rule, one row per test and draw | Seed, draw number, order of the constant coefficient and first recovery. |
| [witness.csv](results/witness.csv) | Seed 280353897, zero-based draw 90 | [witness.cpp](witness.cpp) independently evaluates the polynomial on all four affine lines $Y=a+bT$ modulo $T^{22}$. Bit $j$ is the coefficient of $T^j$. |

The uniform reference in the field and block tables is the finite full-rank product from the [probability theorem](../Pseudo-Proofs/8_precision/3_probability.md). The lower and upper columns are pointwise 95% Wilson endpoints for a Bernoulli proportion under independent draws. The same pseudo-random stream supplies paired outcomes across methods. The estimates are empirical and the theorem uses ideal uniform coefficients.

## Time for grouping

[Raw timings](results/timings.csv) and [medians and quartiles](results/time.csv) are in nanoseconds. [Machine and compiler](results/machine.txt) records the measurement environment. The first 31 draws on each of five binary fibers are timed on one thread. Starting with a prepared fiber tree, a timed call copies the input prefix, lifts, computes the chosen rows, eliminates and groups equal kernel columns. Each timed call is one attempt. The medians retain misses. Input generation, tree preparation, verification, retries and final reconstruction are excluded.

Each method uses its first precision with at least $r-1$ rows plus one. Each input has one untimed warm-up per method followed by five timed pairs with alternating order. The reported time is the median over inputs of the five-run medians. The quartiles are the eighth and twenty-fourth ordered input medians. The elementary products and row elimination used here serve to reproduce the grouping tests. These measurements do not estimate the bit complexity of full factorization.
