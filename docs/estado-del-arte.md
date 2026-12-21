# Estado del arte (consultado el 2026-12-21)

Convención: "verificado" quiere decir que abrimos la fuente y leímos ahí la afirmación
(el resumen de arXiv o el texto del paper), no que revisamos la demostración.

## Cotas superiores

| Cota | Fuente | Estado | Dónde lo leímos |
| --- | --- | --- | --- |
| $r_3(N) \le N\,2^{-O((\log N)^{\beta})}$ para algún $\beta>0$ | Kelley, Meka, *Strong Bounds for 3-Progressions*, [arXiv:2302.05537](https://arxiv.org/abs/2302.05537) (2023) | arXiv (v6, 2024) | resumen de arXiv. El valor $\beta = 1/12$ no está en el resumen; lo atribuye a este paper la introducción de Elsholtz–Roth (abajo) |
| $r_3(N) \le N\exp(-c(\log N)^{1/9})$ | Bloom, Sisask, *An improvement to the Kelley-Meka bounds on three-term arithmetic progressions*, [arXiv:2309.02353](https://arxiv.org/abs/2309.02353) (2023) | arXiv | resumen de arXiv |
| $r_3(N) \le N\exp(-c(\log N)^{1/6}(\log\log N)^{-1})$ | Raghavan, *Improved Bounds for 3-Progressions*, [arXiv:2603.27045](https://arxiv.org/abs/2603.27045) v3 (2026) | preprint sin arbitrar | resumen de arXiv |
| $r_4(N) \ll N(\log N)^{-c}$ | Green, Tao, *New bounds for Szemerédi's theorem, III*, [arXiv:1705.01703](https://arxiv.org/abs/1705.01703) (2017) | arXiv; el resumen dice "accepted for publication in Mathematika" | resumen de arXiv |
| $r_k(N) \ll N\exp(-(\log\log N)^{c_k})$, $k \ge 5$ | Leng, Sah, Sawhney, *Improved Bounds for Szemerédi's Theorem*, [arXiv:2402.17995](https://arxiv.org/abs/2402.17995) (2024) | arXiv | resumen de arXiv |

[erdosproblems.com/3](https://www.erdosproblems.com/3) menciona además una prueba
formalizada y un PDF que afirma $r_k(N) \le N\exp(-(\log N)^{c_k})$ para todo $k \ge 3$.
No lo revisamos y no lo usamos.

## Cotas inferiores para $k=3$

Se escriben como $r_3(N) \ge N\,2^{-(C+o(1))\sqrt{\log_2 N}}$; importa la constante $C$.

| $C$ | Fuente | Estado | Dónde lo leímos |
| --- | --- | --- | --- |
| $2\sqrt2 \approx 2.8284$ | Behrend, Proc. Nat. Acad. Sci. 32 (1946) 331–332, [doi:10.1073/pnas.32.12.331](https://doi.org/10.1073/pnas.32.12.331) | publicado | resumen de Elkin [arXiv:0801.4310](https://arxiv.org/abs/0801.4310), que da la forma $n/(2^{2\sqrt2\sqrt{\log_2 n}}\log^{1/4}n)$; el paper de Behrend no lo abrimos |
| igual $C$, mejor factor de orden inferior | Elkin, [arXiv:0801.4310](https://arxiv.org/abs/0801.4310) (2008); Green, Wolf, [arXiv:0810.0732](https://arxiv.org/abs/0810.0732) (2008) | arXiv; publicados según las referencias de la entrada 4c citada abajo | resúmenes de arXiv |
| $2\sqrt{\log_2(24/7)} \approx 2.6665$ | Elsholtz, Hunter, Proske, Sauermann, [arXiv:2406.12290](https://arxiv.org/abs/2406.12290) (2024) | arXiv | el resumen dice "first quasipolynomial improvement"; el valor está en Elsholtz–Roth, Tabla 1 |
| $2.60685$ | Elsholtz, Roth, *A tower of reducible sets and new lower bounds for three-term progression-free sets in $\mathbb F_p^n$ and in the integers*, [arXiv:2611.40206](https://arxiv.org/abs/2611.40206) (30 nov 2026) | preprint sin arbitrar | texto del paper (Teorema 1.2 y Tabla 1) |

### Diciembre de 2026: resultados sin arbitrar

Desde el preprint de Elsholtz–Roth se publicaron en pocos días muchas mejoras de $C$,
casi todas hechas con asistencia de IA y ninguna arbitrada. La lista está en la
[entrada 4c de la tabla de constantes de optimización de T. Tao](https://teorth.github.io/optimizationproblems/constants/4c.html)
(repo `teorth/optimizationproblems`, archivo `constants/4c.md`, leído el 2026-12-21),
que marca con asterisco las que esperan verificación independiente. Los valores van de
$2.5857$ a alrededor de $2.50533$. Todas dependen del marco de Elsholtz–Roth.

Lo único de esa lista que reprodujimos nosotros: el verificador de A. Gu
(`behrend-constant/verify.py`, commit `313f0c2` de
`FireflySentinel/optimization-constants-llm-experiment`) corre en nuestra máquina y
termina imprimiendo `lambda = 14512951/25000000` y `floor(10^9 C_bound) <= 2505333821`.
Eso confirma la aritmética de su certificado, no la demostración que lo conecta con
$r_3(N)$, que no revisamos.

## Límite del método

Elsholtz–Roth (Sección 7) prueban que su método, por sí solo, no puede dar una
constante $C$ por debajo de $1.41$, usando la cota de Ellenberg–Gijswijt para
$\mathbb F_p^n$. Es un límite del método; no dice nada sobre $r_3(N)$.

## Valores exactos

OEIS [A003002](https://oeis.org/A003002) ($k=3$, hasta $N=211$),
[A003003](https://oeis.org/A003003) ($k=4$, hasta $N=142$),
[A003004](https://oeis.org/A003004) ($k=5$, hasta $N=115$),
[A003005](https://oeis.org/A003005) ($k=6$, hasta $N=147$). Copias en `data/oeis/`.
`scripts/check_oeis.py` recalcula los primeros 40 de cada una y coinciden.
