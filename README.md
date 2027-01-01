# Factoring Bivariate Polynomials over Finite Fields

[![Hexagon](https://img.shields.io/badge/Hexagon-2612.07764-006f73.svg)](https://hexagonmath.org/2612.07764v1)

**[Xuda Ye](https://xuda-ye.com/)** · Purdue University, Mathematics<br>
**Zhihan Zhang** · Université de Montréal, Computer Science and Operations Research

[Paper (PDF)](Paper/main.pdf) · [LaTeX](Paper/main.tex) · [Modular proofs](Pseudo-Proofs/README.md) · [Numerical experiments](Codes/README.md) · [References](Paper/references.bib) · [BibTeX](citation.bib)

[English](#english) · [中文](#中文)

## English

We give a Las Vegas algorithm for factoring dense bivariate polynomials over a finite field $K$. For a nonzero input of total degree $d\ge 1$, put $M=\lceil\log_2\lvert K\rvert\rceil$. [Theorem 1](Paper/sections/01-introduction.tex) gives the expected bit cost

$$
\widetilde O\bigl(dM\max\lbrace d,M\rbrace\bigr).
$$

The algorithm returns the leading coefficient, the distinct normalized irreducible factors over $K$ and their multiplicities. The expectation is over the algorithm's random choices for each fixed input. The parameters $d$ and $M$ can vary independently.

**Over every fixed finite field the optimal degree exponent is two.** The dense table contains $\binom{d+2}{2}$ coefficients in a power basis over the prime field. For $M\le d$ the bound matches its bit length up to logarithmic factors. For $d\ge 3$, even deciding irreducibility requires reading $\Omega(d^2M)$ bits on some squarefree input. [Section 8.4](Paper/sections/08-factorization.tex) separates the cost of univariate factorization when $M$ is large.

### Why recombination matters

Over $\mathbb F_5$, the polynomial $Y^2-X-1$ is irreducible because it is linear in $X$ with unit leading coefficient. Setting $X=0$ splits it into $(Y-1)(Y+1)$. Both local factors belong to the same bivariate factor. The algorithm has to recover such groups without knowing the answer in advance.

| Step | Method | Paper |
| --- | --- | --- |
| [Recombine local factors](Paper/algorithms/recombine.tex) | Project logarithmic derivatives, add trace equations in small characteristic and certify the groups exactly. | Sections 2–4 |
| [Factor a squarefree polynomial](Paper/algorithms/squarefree.tex) | Use a cubic change of coordinates and remove small factors. A count of short Frobenius cycles controls the remaining system size. | Sections 5–7 |
| [Return the factorization over $K$](Paper/algorithms/factor.tex) | Recover multiplicities and multiply conjugate factors to descend to the input field. | Section 8 |

[Appendix A](Paper/appendices/a-planes.tex) treats ordinary factorization in three or more variables. [Appendix B](Paper/appendices/b-absolute.tex) treats absolute factorization in that setting when $M$ is polylogarithmic in the number of coefficients.

### How early can the groups be recovered?

[Appendix C](Paper/appendices/c-precision.tex) fixes a squarefree fiber over a fixed field and partitions its $r$ local factors into a fixed number of blocks. The remaining coefficients of each block are independent and uniform subject to its total degree. With each nonsingleton block of degree at least $m-2$, we give the probability of recovery at the critical precision. One order past the first precision with $r-1$ or more rows gives $m=O(\sqrt r)$ and an exponentially small failure probability in $\sqrt r$.

The [numerical checks](Paper/appendices/c-experiments.tex) cover 114,432 draws over five prime fields. The [code and data](Codes/README.md) reproduce the figure and tables. Timings cover a single grouping attempt.

The [proof guide](Pseudo-Proofs/README.md) links each result to its prerequisites. For earlier complexity bounds, see [Section 1.2](Paper/sections/01-introduction.tex). The [declaration of AI use](Paper/sections/ai-use.tex) appears on page 26.

## 中文

我们给出有限域 $K$ 上稠密二元多项式分解的 Las Vegas 算法。设非零输入的总次数为 $d\ge 1$，令 $M=\lceil\log_2\lvert K\rvert\rceil$。[定理 1](Paper/sections/01-introduction.tex) 给出的期望位复杂度为

$$
\widetilde O\bigl(dM\max\lbrace d,M\rbrace\bigr).
$$

算法返回首项系数、$K$ 上所有互异的规范化不可约因子及其重数。对每个给定的输入，只对算法内部的随机选择取期望。$d$ 与 $M$ 可以独立变化。

**在任意固定有限域上，最优次数指数为二。** 稠密表列出全部 $\binom{d+2}{2}$ 个系数，每个系数用素域上的一组幂基表示。当 $M\le d$ 时，上界与输入位长只差对数因子。当 $d\ge 3$ 时，即使只判定不可约性，某些无重输入也要求读取 $\Omega(d^2M)$ 位。[第 8.4 节](Paper/sections/08-factorization.tex) 单独分析了大域情形下一元分解的费用。

### 为什么需要重组

在 $\mathbb F_5$ 上，$Y^2-X-1$ 关于 $X$ 是首项系数可逆的一次式，因而不可约。令 $X=0$ 后却得到 $(Y-1)(Y+1)$。这两个局部因子来自同一个二元因子。重组的任务就是从截面上的分解找回这样的分组。

| 步骤 | 方法 | 论文 |
| --- | --- | --- |
| [重组局部因子](Paper/algorithms/recombine.tex) | 对对数导数作随机投影，在小特征下补充迹方程，再精确检验分组。 | 第 2–4 节 |
| [分解无重多项式](Paper/algorithms/squarefree.tex) | 作三次坐标变换，移除小因子，利用 Frobenius 短循环计数控制剩余方程组的规模。 | 第 5–7 节 |
| [恢复基域上的分解](Paper/algorithms/factor.tex) | 恢复重数，对共轭因子取积，降回输入域。 | 第 8 节 |

[附录 A](Paper/appendices/a-planes.tex) 讨论三个及以上变量的普通分解。[附录 B](Paper/appendices/b-absolute.tex) 在同一情形下讨论绝对分解，假设 $M$ 至多为系数个数的对数的固定次幂。

### 何时可以提前重组

[附录 C](Paper/appendices/c-precision.tex) 在固定有限域上固定一个无重截面，把 $r$ 个局部因子分成固定数目的块。各块的其余系数在总次数限制下独立均匀选取。假设每个含多个局部因子的块的次数至少为 $m-2$，我们给出临界精度处的分组恢复概率。首次取得至少 $r-1$ 行后再提升一阶，所需精度为 $m=O(\sqrt r)$，失败概率随 $\sqrt r$ 指数衰减。

[数值验证](Paper/appendices/c-experiments.tex) 覆盖五个素域上的 114,432 次抽样。[代码及数据](Codes/README.md) 可复现图表。计时仅涵盖一次分组尝试。

[模块化证明](Pseudo-Proofs/README.md) 列出各结论的依赖关系与阅读顺序。[第 1.2 节](Paper/sections/01-introduction.tex) 比较了已有的复杂度界。[AI 使用说明](Paper/sections/ai-use.tex) 见论文第 26 页。

## Build the paper · 编译论文

With TeX Live and `latexmk`, run the following from the repository root.

安装 TeX Live 和 `latexmk` 后，在仓库根目录运行以下命令。

```sh
cd Paper
latexmk -pdf -interaction=nonstopmode -halt-on-error main.tex
```

[Compiled PDF · 论文全文](Paper/main.pdf) · [Bibliography · 参考文献](Paper/references.bib) · [Cite this paper · 引用本文](citation.bib)
