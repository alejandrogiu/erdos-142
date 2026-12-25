# erdos-142

Trabajo sobre el problema de Erdős #142: fórmula asintótica para el tamaño máximo de
conjuntos sin progresiones aritméticas.

**El problema sigue abierto y este repo no lo resuelve.** Abajo está el enunciado tal
como figura en la fuente, qué se intenta acá y qué contaría como progreso.

## Enunciado (fuente primaria)

Copiado de [erdosproblems.com/142](https://www.erdosproblems.com/142) (T. F. Bloom,
Erdős Problem #142, consultado el 2026-12-21; la página dice "last edited 27 November
2026"; premio: $10000):

> Let $r_k(N)$ be the largest possible size of a subset of $\{1,\ldots,N\}$ that does
> not contain any non-trivial $k$-term arithmetic progression. Prove an asymptotic
> formula for $r_k(N)$.

Referencias de Erdős que da la página: [Er80, p.92], [Er81, p.4], [Er97c], [Va99, 1.27].
Comentarios de la misma página, textuales:

> Erdős remarked this is 'probably unattackable at present'. [...] An asymptotic formula
> is still far out of reach, even for $k=3$.

La página no lista cotas; remite al problema [#3](https://www.erdosproblems.com/3)
para las cotas superiores. Las cotas que usamos, cada una con su fuente primaria
verificada, están en [docs/estado-del-arte.md](docs/estado-del-arte.md).

## Alcance

Para $k=3$ las mejores cotas conocidas tienen formas distintas:

- por abajo, $r_3(N) \ge N\,2^{-C\sqrt{\log_2 N}}$ (Behrend 1946 y mejoras de la constante $C$);
- por arriba, $r_3(N) \le N\exp(-c(\log N)^{\beta})$ con $\beta = 1/9$ (Bloom–Sisask 2023,
  sobre Kelley–Meka 2023).

Ni siquiera se sabe cuál es el exponente correcto de $\log N$, así que una fórmula
asintótica está fuera del alcance de cualquier cómputo finito, y de este repo.

**Qué no se intenta:** probar una fórmula asintótica, ni mejorar las cotas superiores.

**Qué sí se intenta**, en orden:

1. Reproducir valores exactos chicos de $r_k(N)$ y compararlos con OEIS (hecho en este PR).
2. Dejar un mapa del estado del arte con citas primarias verificadas, separando lo
   arbitrado de lo que son preprints o resultados sin revisar.
3. Explorar el método de construcción detrás de las mejoras recientes de la constante
   de Behrend (conjuntos "reducibles" en toros, Elsholtz–Roth 2026): calcular
   exactamente cantidades finitas que ese paper deja abiertas.

**Qué contaría como progreso:** un valor exacto o una cota nueva sobre una cantidad
definida en la literatura, con certificado verificable y con el mejor valor publicado
al lado. Eso sería progreso sobre los límites de un método, no sobre $r_k(N)$ mismo, y
así se va a titular.

## Qué hay en el repo

| Ruta | Contenido | Estado |
| --- | --- | --- |
| `data/oeis/` | b-files y entradas de OEIS A003002–A003005 ($k=3,\dots,6$), bajados el 2026-12-21 | conocido |
| `scripts/check_oeis.py` | recalcula $r_k(N)$ exacto para $N \le 40$, $k = 3,\dots,6$ y compara con OEIS | reproducción |
| `docs/estado-del-arte.md` | cotas conocidas con fuentes | conocido |
| `docs/conjuntos-reducibles.md` | $M(7,2) = 19$ y $v_2 \le 19/49$, con método, certificados y límites | **ya publicado** (ver "Prioridad"); cómputo reproducido por la revisión externa (IA), sin revisión humana |
| `docs/m9-cota.md` | $M(9,2) = 30$ y $v_2 \le 10/27$ | **ya publicado** (ver "Prioridad"); cómputo reproducido por la revisión externa (IA), sin revisión humana |
| `docs/v3-cota.md` | $M(\mathbb Z/3 \times \mathbb Z/3 \times \mathbb Z/9) = 26$ y $v_3 \le 25/81$, con el argumento y los cómputos | **ya publicado** (ver "Prioridad"); cómputo reproducido por la revisión externa (IA), sin revisión humana |
| `docs/v4-cota.md` | $M((\mathbb Z/3)^3 \times \mathbb Z/9) \le 59$ y $v_4 \le 1559/6561$; otra prueba de la cota de $v_3$ | no encontramos una cota anterior; cómputo reproducido por la revisión externa (IA), sin revisión humana |
| `docs/g4-cota.md` | $M((\mathbb Z/3)^3 \times \mathbb Z/9) \le 58$ y $v_4 \le 1540/6561$ | no encontramos una cota anterior; un solo programa, sin revisión externa todavía |
| `docs/progresiones-en-Zm.md` | cotas inferiores de $r_3((\mathbb Z/m\mathbb Z)^n)$ que dan los certificados, para $m$ entre 7 y 17 | consecuencia directa de un principio publicado; no sabemos si son nuevas |
| `reducible/` | `bfs.cpp` (búsqueda exacta), `verify.py` (chequeo independiente de certificados), `cnf.py` y `ordgen.py` (misma pregunta como SAT), `slices.cpp` y `slices_check.cpp` (búsqueda en $\mathbb Z/3 \times \mathbb Z/3 \times \mathbb Z/9$) | código |
| `data/reducible/` | certificados (órdenes de remoción) y salidas de las corridas | datos |

## Resultados

| Cantidad | Mejor valor publicado | Acá | Estado |
| --- | --- | --- | --- |
| $r_k(N)$, $N \le 40$, $k = 3..6$ | OEIS A003002–A003005 | coinciden los 160 | reproducción |
| $M(5,2)$ (Elsholtz–Roth) | 10 | 10 | reproducción |
| $M(7,2)$ | 19 [Çır2026] | 19 | coincide con lo publicado; cómputo reproducido por la revisión externa (IA), sin revisión humana |
| cota superior de $v_2$ (Elsholtz–Roth, problema abierto 4) | $9/25 = 0.36$ [Çır2026] | $10/27 \approx 0.3704$ | **peor que lo publicado**; cómputo reproducido por la revisión externa (IA), sin revisión humana |
| $M(9,2)$ | 30 [Çır2026] | 30 | coincide con lo publicado; cómputo reproducido por la revisión externa (IA), sin revisión humana |
| $M(\mathbb Z/3 \times \mathbb Z/3 \times \mathbb Z/9)$ | 26 [Çır2026], [Don2026] | 26 | coincide con lo publicado; cómputo reproducido por la revisión externa (IA), sin revisión humana |
| cota superior de $v_3$ | $74/243 \approx 0.3045$ [Don2026] | $25/81 \approx 0.3086$ | **peor que lo publicado**; cómputo reproducido por la revisión externa (IA), sin revisión humana |
| cota superior de $v_4$ | $20/81 \approx 0.2469$ | $1540/6561 \approx 0.2347$ | no encontramos una cota anterior. $1559/6561 \approx 0.2376$: cómputo reproducido por la revisión externa (IA). $1540/6561$: un solo programa, sin revisión externa todavía. Sin revisión humana |

$v_2$ es el mayor área de un conjunto reducible del toro bidimensional; su mejor cota
inferior publicada es $0.2943$. Es una cantidad sobre los límites del método de
construcción de Elsholtz–Roth. **No dice nada nuevo sobre $r_3(N)$.**

### Prioridad

Los valores de dimensión 2 y 3 de este repo **no son nuevos**. Nos lo señaló la revisión
de erdosproblemaday.com (entregas `g2qvty` y `njfqra`, 22 de diciembre de 2026):

- **[Çır2026]** F. E. Çıracıoğlu, *Upper bounds for non-midpoint reducible sets in small
  abelian groups*, Zenodo, [10.5281/zenodo.25118662](https://doi.org/10.5281/zenodo.25118662),
  12 de diciembre de 2026. Su resumen da $M((\mathbb Z/7)^2) = 19$,
  $M((\mathbb Z/9)^2) = 30$, $M(C_3^2 \times C_9) = 26$, $M(C_3 \times C_5^2) = 29$,
  $77 \le M((\mathbb Z/15)^2) \le 81$, y de ahí $v_2 \le 9/25$ y $v_3 \le 25/81$, con
  certificados LRAT.
- **[Don2026]** A. S. Donahue, Zenodo,
  [10.5281/zenodo.25240675](https://doi.org/10.5281/zenodo.25240675), 15 de diciembre de
  2026. Su resumen da $M((\mathbb Z/9)^3) \le 222$ y $v_3 \le 74/243$, con
  $M(C_3^2 \times C_9) \le 26$ probado en Lean.

Los dos son anteriores al primer commit de este repo (21 de diciembre). De ambos leímos
solo el resumen del registro (metadatos de DataCite): Zenodo no nos dejó bajar los
archivos, así que no revisamos ni las pruebas ni los certificados. Lo que hay acá para
esos valores es una reproducción independiente, hecha sin conocerlos.

Lo que sigue sin cota anterior que hayamos encontrado es dimensión 4:
$M((\mathbb Z/3)^3 \times \mathbb Z/9) \le 59$ y $v_4 \le 1559/6561$ (y su mejora
posterior a 58 y $1540/6561$, que la revisión del sitio no vio). La revisión del
sitio tampoco encontró una (DataCite y arXiv:2611.40206v1 al 22 de diciembre), pero no
volvió a correr el cómputo.

## Reproducir

```sh
pip install -r requirements.txt
make check        # no escribe nada bajo data/
```

`make check` (unos segundos) hace tres cosas: compara con OEIS, comprueba los
certificados de `data/reducible/` con `reducible/verify.py`, y corre `bfs` en los casos
chicos publicados ($M(5,2) = 10$ con sus 88000 conjuntos, $M(3,3) = 9$).

`make check-m7` (entre 2 y 8 minutos por caso según las opciones del compilador, hasta 1.7 GB cada uno) repite las tres
corridas que prueban $M(7,2) \le 19$ y compara su salida con la guardada. `make check-v3` repite
la búsqueda que prueba $M(\mathbb Z/3 \times \mathbb Z/3 \times \mathbb Z/9) \le 26$. `make check-v4`
repite la de $M((\mathbb Z/3)^3 \times \mathbb Z/9) \le 59$ (unos 20 minutos).
`make check-g4` repite la de $M((\mathbb Z/3)^3 \times \mathbb Z/9) \le 58$ (unos 70 minutos).
`make check-m9` repite las búsquedas de `docs/m9-cota.md` con $K = 32, \dots, 36$ (unos 5
minutos en 8 núcleos); `make check-m9 FULL=1` agrega la de $K = 31$, que es la que prueba
$M(9,2) \le 30$ (unos 35 minutos más).
Usan OpenMP si el compilador acepta `-fopenmp`; si no (Apple clang sin libomp), compilan
igual y corren en un solo hilo.

Para OEIS, `make check` recalcula $r_k(N)$ para $N = 1,\dots,40$ y $k = 3,4,5,6$ (160 valores,
cada uno resuelto a optimalidad probada con CP-SAT) y falla si alguno difiere de OEIS.
El corte en $N = 40$ es por tiempo de cómputo (unos segundos); OEIS llega a $N = 211$
($k=3$), 142 ($k=4$), 115 ($k=5$) y 147 ($k=6$), y esos valores no los recalculamos.
