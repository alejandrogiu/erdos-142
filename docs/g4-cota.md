# $M((\mathbb Z/3)^3 \times \mathbb Z/9) \le 58$ y $v_4 \le 1540/6561$

Igual que en [v4-cota.md](v4-cota.md), de la que esta nota es continuación: esto es sobre
los **límites del método de construcción** de Elsholtz–Roth
([arXiv:2611.40206](https://arxiv.org/abs/2611.40206)), no sobre $r_3(N)$.

## Qué se afirma

Con $G_4 = (\mathbb Z/3)^3 \times \mathbb Z/9$:

1. (cómputo) $M(G_4) \le 58$: ningún subconjunto reducible de $G_4$ tiene 59 puntos. Con
   el certificado de 55 puntos queda $55 \le M(G_4) \le 58$.
2. (argumento) De 1 sale $M((\mathbb Z/9)^4) \le 1540$ y

$$v_4 \le \frac{1540}{6561} \approx 0.23472 .$$

| cota superior de $v_4$ | valor |
| --- | --- |
| Elsholtz–Roth, Tabla 3 | $20/81 \approx 0.24691$ |
| `v4-cota.md` | $1559/6561 \approx 0.23762$ |
| esta nota | $1540/6561 \approx 0.23472$ |

La cota inferior publicada es $0.0918$. No encontramos una cota anterior en dimensión 4
que no sea la de Elsholtz–Roth; no hubo búsqueda bibliográfica exhaustiva (ver "Prioridad"
en el [README](../README.md): en dimensión 2 y 3 sí había, y no la habíamos visto).

**Estado:** un solo programa (`reducible/tricaps19.cpp`), sin segunda implementación para
$d = 4$ y sin revisión externa todavía. Para $d = 3$ hay un recuento independiente (ver
"Comprobaciones").

## El argumento de 2

Notación de `v4-cota.md`: $\Gamma = (\mathbb Z/9)^4$, $H = \{x : 3x = 0\}$,
$Q = \Gamma/H \cong AG(4,3)$. Sea $S \subseteq \Gamma$ reducible y $w(q) = |S \cap q|$
para cada clase $q \in Q$. Entonces:

- $w(q) \le 20$ (cada clase es un cap de $AG(4,3)$);
- en cada recta $\{q, q+t, q+2t\}$ de $Q$ la suma de $w$ es a lo sumo 58 (las tres clases
  forman una clase de una copia de $G_4$, como en `v4-cota.md`, y los subconjuntos y
  trasladados de un conjunto reducible son reducibles).

Sea $F = \{q : w(q) = 20\}$ y $E = \{q : w(q) \le 18\}$. Si $q \ne q'$ están en $F$, el
tercer punto de su recta tiene $w \le 58 - 40 = 18$: está en $E$ (en particular $F$ no
contiene rectas). Si $F \ne \emptyset$, fijamos $q \in F$: las rectas por $q$ y cada uno de
los otros $|F| - 1$ puntos de $F$ son distintas (si dos coincidieran, $F$ contendría una
recta), y dos rectas distintas por $q$ solo comparten $q$, así que sus terceros puntos son
$|F| - 1$ elementos distintos de $E$. Luego $|E| \ge |F| - 1$ y

$$|S| = \sum_q w(q) \le 19 \cdot 81 + |F| - |E| \le 1539 + 1 = 1540 .$$

Si $F = \emptyset$, $|S| \le 1539$. La cota de $v_4$ sale de la Proposición 7.5(b) de
Elsholtz–Roth, como en el paso 1 de `v3-cota.md`.

Con solo las dos restricciones de arriba, 1540 es lo mejor posible: $w = 20$ en un punto
y $19$ en los demás las cumple. Bajar a $M(G_4) \le 57$ daría apenas 1539.

## El cómputo de 1

Coordenadas, Lema A y simetrías: las de `v4-cota.md`. Un conjunto reducible de 59 puntos
corta a las tres clases de $H$ en caps de tamaños $(20, 20, 19)$ en algún orden, porque
cada clase tiene a lo sumo 20.

### Normalización

Sea $S = (A_0, A_1, A_2; u)$ reducible con esos tamaños y $p$ el primer punto que se
remueve (no es punto medio en $S$).

1. Rotando, $p \in A_2$. Quedan tres casos según cuál de las clases tiene 19 puntos:
   I: $|A_2| = 19$; II: $|A_1| = 19$; III: $|A_0| = 19$.
2. En I y II, $A_0$ es un cap máximo; con una afinidad, $A_0 = K$ (el cap fijo). En III
   lo es $A_1$, y con una afinidad $A_1 = K$. Todos los caps de 20 puntos son afínmente
   equivalentes (lo comprueba el programa).
3. Las afinidades $\psi$ que fijan $K$ siguen disponibles, y cambian $u$ por $Lu$, con
   $L$ la parte lineal de $\psi$. Así que alcanza con un $u$ por cada órbita de las partes
   lineales de $\mathrm{Stab}(K)$ sobre $H \setminus \{0\}$. El programa calcula esas
   órbitas con generadores de Schreier: hay 2, de tamaños 20 y 60. **Esta reducción es
   nueva respecto de `tricaps.cpp`**, que recorría los 80 valores de $u$.
4. Con una traslación de las clases que deja fija la clase normalizada, $p = u$. En I y
   II es la cizalla de `v4-cota.md`, $(A_0, A_1 + h, A_2 + 2h)$; en III es
   $(A_0 + h, A_1, A_2 + 2h)$, que también conserva las sumas $a_0 + a_1 + a_2$ porque
   $3h = 0$, y por lo tanto la regla del Lema A.

Que $u \in A_2$ no sea punto medio dice que ningún par cumple $a_0 + a_1 = 0$: en I y II,
$A_1 \cap (-K) = \emptyset$; en III, $A_0 \cap (-K) = \emptyset$.

### La búsqueda

Para cada $u$ representante, `reducible/tricaps19.cpp` recorre:

| caso | clase fija | clase disjunta de $-K$ | $A_2 \ni u$ |
| --- | --- | --- | --- |
| I | $A_0 = K$ | $A_1$: 20-caps (198) | 19-caps |
| II | $A_0 = K$ | $A_1$: 19-caps (7580) | 20-caps |
| III | $A_1 = K$ | $A_0$: 19-caps (7580) | 20-caps |

y pela cada terna con la regla del Lema A (la misma rutina que `tricaps.cpp`).

| $u$ | I | II | III | reducibles |
| --- | --- | --- | --- | --- |
| 1 (órbita de 20) | 633 821 760 | 1 277 078 400 | 1 277 078 400 | 0 |
| 3 (órbita de 60) | 633 821 760 | 1 277 078 400 | 1 277 078 400 | 0 |

En total 6 375 957 120 ternas, ninguna reducible. Tarda unos 70 minutos con 8 hilos y
usa cerca de 1 GB. Salida en `data/reducible/logs/tricaps19_n4.log`; `make check-g4` la
repite.

### Que las listas de caps están completas

Como en `v4-cota.md`: todo cap es equivalente a uno que contiene a $0, e_1, e_2$, y el
programa busca exhaustivamente los de 20 y los de 19 puntos que los contienen.

- 20 puntos: 9234, todos en la órbita de $K$ (682 344 caps).
- 19 puntos: 156 978, **todos contenidos en un cap de 20**. O sea que en $AG(4,3)$ no hay
  caps de 19 puntos fuera de los 13 646 880 que se obtienen sacando un punto a un cap
  máximo. (En $AG(3,3)$ no pasa lo análogo: hay 44 226 caps de 8 puntos que no están en
  ninguno de 9, y el programa los agrega a la lista.)

## Comprobaciones

- **Control positivo, $d = 3$.** El mismo programa con $d = 3$ (tamaños $(9, 9, 8)$)
  tiene que encontrar ternas reducibles, porque $M(G_3) = 26$. Las encuentra: 3030 en
  1 616 472 (`data/reducible/logs/tricaps19_n3.log`, que `make check-v3` repite).
- **Recuento independiente, $d = 3$.** `reducible/tricaps19_check.py` no comparte nada
  con el programa: enumera los caps por su cuenta, arma el grupo con $3g = u$, exige
  directamente que $u$ no sea punto medio (sin pasar por "$A_1$ disjunto de $-K$") y
  pela desde la definición, sin la regla de sumas. Da los mismos seis contadores, y
  además los mismos para un segundo $u$ de cada órbita ($u = 2$ y $u = 19$), que es lo
  que predice la reducción del paso 3. Salida en
  `data/reducible/logs/tricaps19_check_n3.log`.
- **Consistencia con `tricaps.cpp`.** El número de 20-caps, el de disjuntos de $-K$ (198)
  y la búsqueda de los que contienen a $0, e_1, e_2$ (9234) coinciden con
  `tricaps_n4.log`.

**Lo que no está comprobado por fuera:** el cómputo de $d = 4$ (un solo programa), la
normalización (un argumento) y, en particular, la reducción de 80 valores de $u$ a 2, que
para $d = 4$ no se contrastó con una corrida sin ella (serían unas 46 horas).

## Lo que no salió

- El valor exacto de $M(G_4)$ sigue sin conocerse: $55 \le M(G_4) \le 58$.
- Descartar 58 puntos (tamaños $(20, 20, 18)$ y $(20, 19, 19)$) pide del orden de
  $10^{11}$ ternas con este método, y solo bajaría la cota de 1540 a 1539. No lo
  intentamos.
