# Conjuntos reducibles: $M(7,2) = 19$ y la cota $v_2 \le 19/49$

Esto es sobre los **límites de un método de construcción**, no sobre $r_3(N)$.
Una cota superior para $v_2$ dice cuánto puede dar, como máximo, un bloque
bidimensional en las construcciones tipo Behrend de Elsholtz–Roth; no acerca las cotas
de $r_3(N)$ entre sí.

## Lo conocido (Elsholtz–Roth, [arXiv:2611.40206](https://arxiv.org/abs/2611.40206))

Definición 2.1 del paper: en un grupo abeliano $G$, un punto $y \in S$ es *punto medio*
de $S$ si hay $x \ne z$ en $S$ con $x + z = 2y$. $S$ es *reducible* si sus puntos se
pueden sacar de a uno de modo que ningún punto, al momento de sacarlo, sea punto medio
de lo que queda.

Sección 7 del paper:

- $M(m,d)$ es el mayor tamaño de un subconjunto reducible de $(\mathbb Z/m\mathbb Z)^d$,
  y $v_d$ el supremo del volumen de los subconjuntos medibles reducibles del toro $[0,1)^d$.
- Proposición 7.2: $M(3,d) = 2, 4, 9, 20, 45, 112$ para $d = 1,\dots,6$ (son los caps de
  $AG(d,3)$); $M(5,1) = 3$ y $M(5,2) = 10$, este último por enumeración: 88000 conjuntos
  reducibles de 10 puntos y ninguno de 11.
- Proposición 7.5(b): $v_d \le M(m,d)/m^d$ para todo $m \ge 2$.
- Corolario 7.6 y Tabla 3: $0.2943 \le v_2 \le 10/25 = 2/5$. Textual: "we expect that
  it is far below 2/5". El problema abierto (4) de la Sección 8 pregunta cuál es $v_2$.

La entrada 4c de la tabla de Tao lista además un bloque bidimensional de área
$\approx 0.295876$ (Van Horn, sin arbitrar, con asterisco). No lo revisamos.

## Lo reproducido acá

Con `reducible/bfs.cpp` (método abajo):

| Cantidad | Publicado | Recalculado |
| --- | --- | --- |
| $M(3,3)$ | 9 | 9 |
| $M(5,1)$ | 3 | 3 |
| $M(5,2)$ | 10 | 10 |
| conjuntos reducibles de 10 puntos en $(\mathbb Z/5)^2$ | 88000 | 88000 |
| $M(\mathbb Z/35)$, por la cota de reflexión y el intervalo | 18 | 18, y también 18 para $\mathbb Z/5 \times \mathbb Z/7$, que es el mismo grupo |

## Lo que calculamos

> **Corrección (25 de diciembre de 2026).** Esto ya estaba publicado cuando lo hicimos:
> ver "Prioridad" en el [README](../README.md) ([Çır2026], 12 de diciembre; además da
> $v_2 \le 9/25$, mejor que cualquier cota de esta nota). Lo de
> abajo queda como reproducción independiente.

Cuando escribimos esto no encontramos estos valores en el paper ni en los repos que consultamos
(`teorth/optimizationproblems`, `ZachL111/erdos-142`). No hicimos una búsqueda
bibliográfica exhaustiva, y resultó que sí estaban publicados.

**Afirmación.** $M(7,2) = 19$. Por la Proposición 7.5(b) de Elsholtz–Roth, entonces

$$v_2 \le \frac{19}{49} \approx 0.38776 .$$

| Cota superior de $v_2$ | Fuente |
| --- | --- |
| $2/5 = 0.4$ | Elsholtz–Roth, Corolario 7.6 (de $M(5,2) = 10$) |
| $19/49 \approx 0.38776$ | este repo (de $M(7,2) = 19$) |

La mejor cota inferior publicada es $0.2943$, así que la brecha sigue siendo grande.

### Cota inferior: $M(7,2) \ge 19$

Certificado: `data/reducible/Z7x2_19.json`, un orden de remoción de 19 puntos.
`reducible/verify.py` lo comprueba por fuerza bruta desde la definición y no comparte
código con la búsqueda. El conjunto (fila $x$, columna $y$):

```
##.#.#.
.#....#
#......
.#..##.
#....##
##...##
..#...#
```

### Cota superior: $M(7,2) \le 19$

`reducible/bfs.cpp` enumera por niveles. Los tres hechos que usa:

1. **Orden de agregado.** Invertir un orden de remoción da un orden en el que cada punto
   nuevo no es punto medio de dos puntos distintos ya agregados. El conjunto
   $\mathrm{Mid}(S)$ de puntos medios de pares de $S$ depende solo de $S$, así que el
   nivel $j+1$ es $\{S \cup \{y\} : S \text{ en el nivel } j,\ y \notin S \cup \mathrm{Mid}(S)\}$,
   sin repetidos. Todo conjunto reducible de $j$ puntos que extiende el arranque aparece
   en el nivel $j$, salvo los podados.
2. **Poda.** Si $T \supseteq S$ se alcanza desde $S$, entonces $T \setminus S$ está en
   $A(S)$, el complemento de $S \cup \mathrm{Mid}(S)$, y $T$ tiene a lo sumo 4 puntos en
   cada recta (un subconjunto reducible de $\mathbb Z/7$ tiene a lo sumo $(7+1)/2$
   puntos; Elsholtz–Roth, Proposición 7.1). Luego, para cada una de las 8 direcciones,
   $|T| \le |S| + \sum_L \min(|A(S) \cap L|,\ 4 - |S \cap L|)$, con $L$ recorriendo las 7
   rectas paralelas. Se descarta $S$ si alguna de esas cotas es menor que 20.
3. **Simetría.** Las biyecciones afines de $(\mathbb Z/7)^2$ preservan la relación
   $x + z = 2y$. Dado un orden de agregado $y_1, y_2, y_3, \dots$, una biyección afín
   lleva $y_1 \mapsto (0,0)$, $y_2 \mapsto (1,0)$, y $y_3$ a $(0,1)$ si no está en la
   recta por $y_1, y_2$, o a $(c,0)$ con $c \in \{2,3,5,6\}$ si está ($c = 4$ es el punto
   medio de $(0,0)$ y $(1,0)$). La reflexión $x \mapsto 1 - x$ intercambia los dos
   primeros puntos, cuyo orden es indistinto, e identifica $c$ con $1 - c$: quedan
   $c = 2$ y $c = 3$. Alcanza con tres arranques: $(0,0),(1,0)$ seguidos de $(0,1)$,
   $(2,0)$ o $(3,0)$.

Los tres arranques terminan sin conjuntos en el nivel 16 (salidas en
`data/reducible/logs/`), o sea que ningún conjunto reducible de 16 puntos puede
extenderse a 20. Cada corrida tarda entre 1.5 y 2.5 minutos compilada con `-march=native`, y varias veces más con el `-O2` solo del Makefile; usa hasta 1.7 GB. `make check-m7` las repitió con ese segundo binario y las salidas coinciden.

### Segunda comprobación, con otro método

`reducible/cnf.py` escribe la misma pregunta como fórmula SAT (variables de pertenencia
y un orden total; no comparte código con `bfs.cpp`). Con Kissat 4.0.5:

| Arranque | Resultado |
| --- | --- |
| $(0,0),(1,0),(0,1)$ | UNSATISFIABLE |
| $(0,0),(1,0),(3,0)$ | UNSATISFIABLE |
| $(0,0),(1,0),(2,0)$ | UNSATISFIABLE (más de 20 minutos de CPU; los otros dos, menos) |

Las salidas están en `data/reducible/logs/kissat_*.log`, cada una con la versión de
Kissat y el SHA-256 del CNF que genera `cnf.py`. No pedimos ni verificamos pruebas
DRAT, así que esto confía en Kissat.

### En qué descansa la afirmación

- En que `bfs.cpp` no tenga errores. A favor: reproduce $M(5,2) = 10$ con el conteo
  exacto de 88000, $M(3,3) = 9$, el valor 18 para $\mathbb Z/35$ escrito de dos maneras,
  y coincide con Kissat en los tres casos de $m = 7$. Con $K = 19$ el mismo programa
  encuentra conjuntos de 19 puntos, así que la poda no los descarta.
- En la Proposición 7.5(b) de Elsholtz–Roth, que usamos sin revisar su demostración; el
  paper no está arbitrado.
- Nadie fuera de esta sesión revisó nada de esto.

## Valores auxiliares (no mejoran ninguna cota)

Para $m$ par la cota $M(m,2)/m^2$ es peor, por los puntos de 2-torsión.

| Grupo | $M$ | $M/|G|$ | Cómo |
| --- | --- | --- | --- |
| $(\mathbb Z/4)^2$ | 9 | 0.5625 | `bfs`, en `make check` |
| $(\mathbb Z/6)^2$ | 16 | 0.4444 | `bfs 6,6 17 0` (salida en `data/reducible/logs/Z6x2_K17.log`); el conjunto de 16 es el producto $\{0,1,2,3\}^2$ |
| $\mathbb Z/3 \times \mathbb Z/9$ | 12 | 0.4444 | `bfs`, en `make check` |
| $(\mathbb Z/8)^2$ | $\ge 27$ | $\ge 0.4219$ | solo cota inferior (certificado `Z8x2_27.json`) |

## Lo que no salió

- **$m = 9$ con `bfs`.** Con `bfs` y $K = 32$ los niveles crecen 75, 2763, 66557,
  1177227, 16274652 (niveles 4 a 8) y cortamos ahí. Salió después con otro método
  (clases de $3(\mathbb Z/9)^2$): $M(9,2) = 30$ y $v_2 \le 10/27$, en
  [m9-cota.md](m9-cota.md).
- **$m = 11$.** Solo la cota inferior $M(11,2) \ge 42$ (`Z11x2_42.json`, recocido
  simulado).
- **Dimensión 3.** La cota conocida es $v_3 \le 1/3$ (de $M(3,3) = 9$). Mejorarla con
  $m = 5$ pide $M(5,3) \le 41$ sobre 125 puntos (el recocido da $\ge 36$, certificado
  `Z5x3_36.json`); no lo intentamos.
- **Grupos no cuadrados.** $\mathbb Z/a \times \mathbb Z/b$ con $a, b$ coprimos es
  cíclico y da densidad cerca de $1/2$. $\mathbb Z/3 \times \mathbb Z/9$ da $12/27$,
  peor que $19/49$.
