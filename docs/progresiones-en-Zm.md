# Qué dan los certificados para conjuntos sin progresiones en $(\mathbb Z/m\mathbb Z)^n$

Esta nota es la única del repo que habla de conjuntos **sin progresiones de 3
términos**, y no solo de los límites de un método. Pero es sobre $(\mathbb Z/m\mathbb
Z)^n$ con $m$ fijo y $n \to \infty$, **no** sobre los enteros: no dice nada de $r_3(N)$
ni de la fórmula asintótica que pide el problema 142.

## El principio (publicado)

Elsholtz–Proske–Sauermann ([arXiv:2401.12802](https://arxiv.org/abs/2401.12802),
Proposición 2.4), citado como Proposición 2.2 en Elsholtz–Roth
([arXiv:2611.40206](https://arxiv.org/abs/2611.40206)): si $S \subseteq (\mathbb
Z/m\mathbb Z)^d$ es reducible, entonces $(\mathbb Z/m\mathbb Z)^n$ contiene un conjunto
sin progresiones de 3 términos de tamaño $|S|^{n/d - O(\log n)}$.

Con $\rho(m) = \lim_n r_3((\mathbb Z/m\mathbb Z)^n)^{1/n}$ (Elsholtz–Roth, Observación
7.4), cada conjunto reducible da $\rho(m) \ge |S|^{1/d}$. Así que **cada certificado de
`data/reducible/` es una cota inferior de $\rho(m)$**, verificable con `verify.py`.

## Productos

**Lema.** Si $m_1$ y $m_2$ son coprimos, $M(m_1 m_2, d) \ge M(m_1,d)\,M(m_2,d)$ y
$\rho(m_1 m_2) \ge \rho(m_1)\,\rho(m_2)$.

*Demostración.* Por el teorema chino $(\mathbb Z/m_1m_2)^d \cong (\mathbb Z/m_1)^d
\times (\mathbb Z/m_2)^d$. Como son coprimos, podemos suponer $m_1$ impar. Sean $S_1,
S_2$ reducibles. En $S_1 \times S_2$ se remueven las fibras $\{s\} \times S_2$ siguiendo
el orden de remoción de $S_1$ y, dentro de cada fibra, los puntos en el orden de $S_2$.
Supongamos que al remover $(s,t)$ hay $x \ne z$ restantes con $x + z = 2(s,t)$. Si $x_1
\ne z_1$, entonces $s$ es punto medio de dos puntos distintos de lo que queda de $S_1$,
absurdo. Si $x_1 = z_1$, entonces $2x_1 = 2s$ y, por ser $m_1$ impar, $x_1 = s$; luego
$x_2 \ne z_2$ están en lo que queda de $S_2$ y $x_2 + z_2 = 2t$, absurdo. La segunda
desigualdad es más simple: el producto de dos conjuntos sin progresiones de 3 términos
no tiene progresiones. $\square$

Todo $(\mathbb Z/2)^d$ es reducible ($x + z = 2y = 0$ obliga $x = z$), así que
$\rho(2m) \ge 2\rho(m)$ para $m$ impar. Este lema y la observación sobre $m = 10$ son de
la revisión externa (issue 12).

## La tabla

"Clásica" es $(m+1)/2$ para $m$ impar (Salem–Spencer, Behrend) y $(m+2)/2$ para $m$ par
(Elsholtz–Pach, [arXiv:1903.08266](https://arxiv.org/abs/1903.08266)). "General" es
$0.554993\,m$ (Elsholtz–Roth, Teorema 1.1(b)), que vale para todo $m$. "Mejor producto"
es la mejor cota que da el lema con factores coprimos, usando para cada factor la mejor
cota que conocemos; "—" si $m$ es potencia de primo.

| $m$ | certificado | $\rho(m) \ge$ | clásica | general | mejor producto |
| --- | --- | --- | --- | --- | --- |
| 5 | `Z5x3_36.json` | $36^{1/3} \approx 3.3019$ | 3 | 2.775 | — |
| 7 | `Z7x3_83.json` | $83^{1/3} \approx 4.3621$ | 4 | 3.885 | — |
| 8 | `Z8x2_27.json` | $\sqrt{27} \approx 5.1962$ | 5 | 4.440 | — |
| 9 | `Z9x2_30.json` | $\sqrt{30} \approx 5.4772$ | 5 | 4.995 | — |
| 10 | `Z10x3_288.json` | $2 \cdot 36^{1/3} \approx 6.6039$ | 6 | 5.550 | es el producto $2 \times 5$ |
| 11 | `Z11x2_42.json` | $\sqrt{42} \approx 6.4807$ | 6 | 6.105 | — |
| 12 | `Z12x2_53.json` | $\sqrt{53} \approx 7.2801$ | 7 | 6.660 | $\rho(4)\rho(3) \ge 3 \cdot 2.2202 \approx 6.661$ |
| 13 | `Z13x2_58.json` | $\sqrt{58} \approx 7.6158$ | 7 | 7.215 | — |
| 16 | `Z16x2_82.json` | $\sqrt{82} \approx 9.0554$ | 9 | 8.880 | — |
| 17 | `Z17x2_94.json` | $\sqrt{94} \approx 9.6954$ | 9 | 9.435 | — |

**La fila de $m = 10$ no es un resultado de búsqueda.** El recocido había dado 40 puntos
en dimensión 2 (`Z10x2_40.json`, $\sqrt{40} \approx 6.3246$), que es exactamente
$M(2,2) \cdot M(5,2) = 4 \cdot 10$ y queda por debajo del producto $(\mathbb Z/2)^3
\times S$ con el $S$ de 36 puntos de $m = 5$. `Z10x3_288.json` es ese producto, pasado
por el teorema chino. Con la cota no publicada $3.3074$ para $m = 5$ (ver abajo) el
producto da $6.6148$.

Para $m = 12$ los factores son $\rho(4) \ge 3$ (clásica) y $\rho(3) \ge 2.2202$
(Elsholtz–Hunter–Proske–Sauermann, [arXiv:2406.12290](https://arxiv.org/abs/2406.12290),
según la lectura de la revisión; no lo releímos acá). El otro producto, $\rho(2) \cdot
\rho(6)$, no aplica: 2 y 6 no son coprimos.

Para $m = 7$, la dimensión 2 da a lo sumo $\sqrt{19} \approx 4.3589$, porque
$M(7,2) = 19$ es exacto ([conjuntos-reducibles.md](conjuntos-reducibles.md)). El
conjunto de 83 puntos en dimensión 3 lo supera por poco ($83 > 19^{3/2} \approx 82.8$),
así que para $m = 7$ la densidad por dimensión **sí crece** al pasar de dimensión 2 a 3.

## Qué es nuevo y qué no: lo que sabemos y lo que no

- **$m = 5$ no es nuevo.** Elsholtz–Roth (introducción) dicen que el primer autor y
  estudiantes tienen, en trabajo no publicado, un conjunto reducible de 36 puntos en
  dimensión 3 y, con un refinamiento, $r_3(\mathbb F_5^n) \ge 3.3074^n$. Nuestro
  certificado de 36 puntos es un redescubrimiento y queda por debajo de eso. La cota
  publicada anterior es $35^{1/3} \approx 3.271$ (citada en arXiv:2401.12802).
- **$m = 7$ a $13$, $16$ y $17$: no sabemos si son nuevos.** Superan a la cota clásica y a la
  general, pero para módulos chicos suele haber construcciones específicas y **no
  hicimos una búsqueda bibliográfica que alcance para afirmar que no hay una mejor**.
  Hay que tratarlo como "mejor que la clásica, la general y los productos", nada más.
  La comparación se hizo contra cinco trabajos: los tres citados arriba
  (arXiv:2401.12802, arXiv:2611.40206, arXiv:1903.08266), que leímos, y dos que leyó la
  revisión externa: arXiv:2406.12290 (Elsholtz–Hunter–Proske–Sauermann) y
  arXiv:2211.02588 (Elsholtz–Klahn–Lipnik, solo progresiones de largo $k \ge 4$).
  Ninguno da cotas específicas de $r_3$ para estos $m$.
- **$m = 10$ no es nuevo en ningún sentido útil**: es un producto con $m = 5$.
- **$m = 15$ no mejora lo conocido.** La búsqueda dio 75 puntos en dimensión 2,
  $\sqrt{75} \approx 8.660$, por debajo del $8.785^n$ que mencionan Elsholtz–Roth.
- En todos los casos la ganancia sobre la cota clásica se achica al crecer $m$, y la
  densidad de los conjuntos encontrados baja de $0.39$ ($m = 7$) a $0.33$ ($m = 17$).

## Cómo se encontraron

`reducible/anneal.cpp`: recocido simulado sobre órdenes de agregado. Una permutación del
grupo se decodifica agregando cada punto que no sea punto medio de dos anteriores, así
que todo lo que produce es reducible por construcción; igual, lo que cuenta es que el
certificado pase `verify.py`. Es heurístico: no dice nada sobre el máximo. Reemplaza a
la búsqueda golosa de antes ($M(11,2) \ge 41$ pasa a $\ge 42$ y $M(5,3) \ge 34$ a
$\ge 36$); para $m = 9$ no superó los 30 puntos que ya había.
