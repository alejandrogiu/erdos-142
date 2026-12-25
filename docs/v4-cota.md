# Tres caps máximos no conviven: $v_4 \le 1559/6561$, y otra prueba de $v_3 \le 25/81$

Igual que en [conjuntos-reducibles.md](conjuntos-reducibles.md) y
[v3-cota.md](v3-cota.md): esto es sobre los **límites del método de construcción** de
Elsholtz–Roth ([arXiv:2611.40206](https://arxiv.org/abs/2611.40206)), no sobre $r_3(N)$.

**Continuación:** [g4-cota.md](g4-cota.md) mejora las dos cotas de esta nota a
$M(G_4) \le 58$ y $v_4 \le 1540/6561$ (sin revisión externa todavía).

## Lo conocido

Elsholtz–Roth, Corolario 7.6 y Tabla 3: $0.0918 \le v_4 \le 20/81 \approx 0.24691$. La
cota superior sale de $M(3,4) = 20$, el cap máximo de $AG(4,3)$ (Pellegrino 1970).

## Lo nuevo

No encontramos una cota anterior en dimensión 4, y la revisión de erdosproblemaday.com
tampoco (22 de diciembre de 2026); no hubo búsqueda bibliográfica exhaustiva. La cota
de $v_3$ que este programa vuelve a dar sí estaba publicada (ver "Prioridad" en el
[README](../README.md)). La revisión
externa (una IA, no un matemático) reprodujo el cómputo con un programa propio; ver
"Comprobaciones".

Sea $G_d = (\mathbb Z/3)^{d-1} \times \mathbb Z/9$ y $M_d = M(3,d)$ el tamaño del cap
máximo de $AG(d,3)$ ($M_3 = 9$, $M_4 = 20$).

1. (cómputo) $M(G_4) \le 59 = 3 M_4 - 1$: ningún subconjunto reducible de
   $(\mathbb Z/3)^3 \times \mathbb Z/9$ tiene 60 puntos. El mismo programa vuelve a dar
   $M(G_3) \le 26$, por un camino distinto de los de `v3-cota.md`.
2. (argumento, el paso 4 de `v3-cota.md` en general) Si $M(G_d) \le 3M_d - 1$ entonces

$$M((\mathbb Z/9)^d) \le M_d^2 + (3^d - M_d)(M_d - 1), \qquad
  v_d \le \frac{M_d^2 + (3^d - M_d)(M_d - 1)}{9^d} .$$

| $d$ | cota publicada de $v_d$ | cota de este repo |
| --- | --- | --- |
| 3 | $1/3 \approx 0.33333$ | $225/729 = 25/81 \approx 0.30864$ |
| 4 | $20/81 \approx 0.24691$ | $1559/6561 \approx 0.23762$ |

Las cotas inferiores publicadas son $0.1658$ y $0.0918$: la brecha sigue siendo grande.
No sabemos cuánto vale $M(G_4)$: está entre 55 y 59 (ver "Lo que no salió").

## El argumento de 2

Es el paso 4 de `v3-cota.md` con $d$ en lugar de 3; lo repetimos corto. Sea
$\Gamma = (\mathbb Z/9)^d$, $H = \{x : 3x = 0\} \cong (\mathbb Z/3)^d$, $Q = \Gamma/H
\cong (\mathbb Z/3)^d$. Para $S \subseteq \Gamma$ reducible, cada clase de $H$ tiene a lo
sumo $M_d$ puntos de $S$. Tres clases $q, q+t, q+2t$ ($t \ne 0$) forman una clase de un
subgrupo de orden $3^{d+1}$ cuya 3-torsión es $H$ y que tiene un elemento de orden 9, o
sea de una copia de $G_d$; por hipótesis suman a lo sumo $3M_d - 1$. Entonces el conjunto
$F$ de clases con exactamente $M_d$ puntos no contiene ninguna recta de $AG(d,3)$: es un
cap, $|F| \le M_d$, y $|S| \le M_d |F| + (M_d - 1)(3^d - |F|)$. La cota para $v_d$ sale
del paso 1 de `v3-cota.md` aplicado a $\Gamma$.

## El cómputo de 1

### Coordenadas

Sea $g = (0,\dots,0,1) \in G_d$ y $u = 3g \in H$. Las clases de $H$ son $C_k = H + kg$,
$k = 0, 1, 2$, y a cada punto $h + kg$ de $C_k$ le asignamos su coordenada $h \in H$. Un
conjunto $S \subseteq G_d$ es entonces una terna $(A_0, A_1, A_2)$ de subconjuntos de
$H \cong (\mathbb Z/3)^d$.

**Lema A.** Si $S$ es reducible, cada $A_k$ es un cap de $AG(d,3)$ (Elsholtz–Roth,
Proposición 7.2(a), más invariancia por traslación). Si $x + z = 2y$ con $x \ne z$, las
clases de $x, z, y$ son iguales o las tres distintas; como cada $A_k$ es un cap, quedan
solo las ternas con un punto en cada clase. Para $a_k \in A_k$, en coordenadas de $H$
(donde $2 = -1$):

- $a_1$ es punto medio de $a_0, a_2$ $\iff$ $a_0 + a_1 + a_2 = 0$;
- $a_0$ es punto medio de $a_1, a_2$ $\iff$ $a_0 + a_1 + a_2 = -u$;
- $a_2$ es punto medio de $a_0, a_1$ $\iff$ $a_0 + a_1 + a_2 = u$.

(Cuenta: en $G_d$, $a_0 + a_2 - 2a_1 = h_0 + h_2 + 2g - 2h_1 - 2g = h_0 + h_1 + h_2$;
$a_1 + a_2 - 2a_0 = h_0 + h_1 + h_2 + 3g$; $a_0 + a_1 - 2a_2 = h_0 + h_1 + h_2 - 3g$.)

Así que la reducibilidad de $S$ depende solo de $(A_0, A_1, A_2; u)$ a través de las
sumas $a_0 + a_1 + a_2$.

### Simetrías

Cada una de estas operaciones manda ternas reducibles en ternas reducibles, porque
conserva la regla del Lema A:

- **Rotación** (traslación por $g$): $(A_0, A_1, A_2; u) \mapsto (A_2 + u, A_0, A_1; u)$.
- **Afín**: $(A_0, A_1, A_2; u) \mapsto (\psi A_0, \psi A_1, \psi A_2; Lu)$ para
  $\psi(x) = Lx + c$, $L \in GL(d,3)$, $c \in H$ (la suma de una terna pasa de $\sigma$ a
  $L\sigma + 3c = L\sigma$).
- **Cizalla**: $(A_0, A_1, A_2; u) \mapsto (A_0, A_1 + h, A_2 + 2h; u)$ para $h \in H$
  (la suma cambia en $3h = 0$).

### Normalización

Supongamos que $S$ es reducible con $|A_0| = |A_1| = |A_2| = M_d$. Sea $p$ un punto de
$S$ que no es punto medio (el primero que se remueve).

1. Rotando, $p \in A_2$.
2. Todos los caps de $M_d$ puntos de $AG(d,3)$ son afínmente equivalentes para $d = 3,
   4$ (lo comprueba el programa, ver "Que la lista de caps está completa"; acá no
   se usa ninguna referencia para esto). Con una afinidad,
   $A_0 = K$, un cap fijo. Ahora $u$ es un vector no nulo cualquiera.
3. Con una cizalla (que no toca $A_0$), $p = u$.

Que $u \in A_2$ no sea punto medio dice que ningún par cumple $a_0 + a_1 + u = u$, o sea
$A_1 \cap (-K) = \emptyset$.

### La búsqueda

`reducible/tricaps.cpp` recorre todos los $u \ne 0$, todos los caps máximos $A_1$
disjuntos de $-K$ y todos los caps máximos $A_2$ que contienen a $u$, y a cada terna la
pela desde la regla del Lema A.

| $d$ | caps máximos | disjuntos de $-K$ | ternas probadas | reducibles |
| --- | --- | --- | --- | --- |
| 3 | 2106 | 2 | 36 504 | 0 |
| 4 | 682 344 | 198 | 2 668 723 200 | 0 |

$d = 3$ tarda centésimas de segundo; $d = 4$ unos 19 minutos con 8 hilos. Salidas en
`data/reducible/logs/tricaps_n3.log` y `tricaps_n4.log`; `make check-v3` repite $d = 3$ y
`make check-v4` repite $d = 4$.

### Que la lista de caps está completa

El programa genera la órbita de $K$ bajo $AGL(d,3)$ y después busca exhaustivamente
todos los caps máximos que contienen a $0, e_1, e_2$. Tres puntos de un cap nunca están
alineados y $AGL(d,3)$ es transitivo en las ternas no alineadas, así que todo cap máximo
es equivalente a uno de esos. La búsqueda encuentra 63 ($d = 3$) y 9234 ($d = 4$), todos
en la órbita. Los tamaños de órbita 2106 y 682 344 corresponden a estabilizadores de
orden 144 y 2880.

### Comprobaciones

- **Control positivo.** Con el cuarto argumento ($A_2$ con un punto menos) el mismo
  código encuentra ternas reducibles para $d = 3$; `reducible/tricaps_cert.py` pasa una
  a coordenadas de $G_3$ y `verify.py` la acepta como conjunto reducible de 26 puntos.
  Esto prueba de punta a punta el Lema A tal como está programado.
- **$d = 3$ por otros tres caminos**: `slices.cpp`, `slices_check.cpp` y `sat_v3.py`
  (ver `v3-cota.md`), que no usan ni las coordenadas ni la normalización de acá.
- **$d = 4$, segundo programa.** La revisión externa (Claude, issue 11) escribió un
  buscador propio en C++, sin código de este repo: enumera los caps máximos por su
  cuenta (los que contienen el marco afín $0, e_1, \dots, e_d$, más la clausura de
  órbita), arma el grupo con $3g = u$ y pela cada terna desde la definición, sin la
  regla de sumas del Lema A. Obtuvo los mismos números: 682 344 caps, 198 disjuntos de
  $-K$, 2 668 723 200 ternas y 0 reducibles; para $d = 3$, 36 504 ternas y 0
  reducibles. Ese programa no está en este repo.
- **Alcance de esa comprobación.** Confirma el cómputo, no la normalización: los dos
  programas recorren las ternas normalizadas ($A_0 = K$, $p = u \in A_2$). La
  normalización es un argumento, que la revisión rehízo a mano.
- **SAT: sin resultado.** Un intento parcial con Kissat (el cap $A_0$ fijo, una sola
  dirección $u$) no terminó en 15 minutos y lo cortamos.

## Lo que no salió

- **El valor exacto de $M(G_4)$.** Solo sabemos $55 \le M(G_4) \le 59$. La cota
  inferior es el certificado `data/reducible/Z3x3xZ9_55.json` (búsqueda heurística por
  recocido simulado, verificado con `verify.py`). Una búsqueda parcial de ternas de
  tamaños $(20, 20, 19)$ (un solo $u$ de los 80, 634 millones de ternas, con $A_2$
  dentro de un cap máximo) no encontró ninguna y la cortamos. Si fuera
  $M(G_4) \le 58$ la cota de $v_4$ bajaría un poco más.
- $d = 5$ y $d = 6$ ($M_5 = 45$, $M_6 = 112$) darían
  $v_5 \le 10737/59049$ y $v_6 \le 81031/531441$ si los caps máximos fueran únicos salvo afinidad y ninguna terna fuera reducible.
  Ninguna de las dos cosas está verificada acá: la unicidad no la comprobamos ni leímos
  una referencia que la pruebe, y hay
  muchísimos más caps máximos y este programa los guarda todos en memoria. No lo
  intentamos.
