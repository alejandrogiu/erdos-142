# $M(\mathbb Z/3 \times \mathbb Z/3 \times \mathbb Z/9) = 26$ y la cota $v_3 \le 25/81$

Igual que en [conjuntos-reducibles.md](conjuntos-reducibles.md): esto es sobre los
**límites del método de construcción** de Elsholtz–Roth
([arXiv:2611.40206](https://arxiv.org/abs/2611.40206)), no sobre $r_3(N)$.

## Lo conocido

$v_3$ es el supremo del volumen de los subconjuntos medibles reducibles del toro
$[0,1)^3$. Elsholtz–Roth, Corolario 7.6 y Tabla 3: $0.1658 \le v_3 \le 9/27 = 1/3$. La
cota superior sale de $M(3,3) = 9$ (el cap máximo de $AG(3,3)$) y de su Proposición
7.5(b), $v_d \le M(m,d)/m^d$.

## Lo que calculamos

> **Corrección (25 de diciembre de 2026).** Esto ya estaba publicado cuando lo hicimos:
> ver "Prioridad" en el [README](../README.md) ([Çır2026], 12 de diciembre; y [Don2026] da
> $v_3 \le 74/243$, mejor que $25/81$). Lo de
> abajo queda como reproducción independiente.

Cuando escribimos esto no lo encontramos en el paper ni en los repos consultados; no hubo búsqueda
bibliográfica exhaustiva.

**Afirmación.** Sea $G = \mathbb Z/3 \times \mathbb Z/3 \times \mathbb Z/9$.

1. (cómputo) El mayor subconjunto reducible de $G$ tiene 26 puntos: $M(G) = 26$.
2. (consecuencia, a mano) Todo subconjunto reducible de $(\mathbb Z/9)^3$ tiene a lo
   sumo 225 puntos, y por lo tanto

$$v_3 \le \frac{225}{729} = \frac{25}{81} \approx 0.30864 .$$

| Cota superior de $v_3$ | Fuente |
| --- | --- |
| $1/3 \approx 0.33333$ | Elsholtz–Roth, Corolario 7.6 (de $M(3,3) = 9$) |
| $26/81 \approx 0.32099$ | este repo, de $M(G) = 26$ sola (pasos 1 a 3) |
| $25/81 \approx 0.30864$ | este repo, agregando el paso 4 |

La mejor cota inferior publicada es $0.1658$: la brecha sigue siendo grande.

### Paso 1: la cota $\operatorname{vol} R \le M(G)/|G|$ vale para cualquier subgrupo finito del toro

Elsholtz–Roth lo enuncian para $(\mathbb Z/m)^d$ (Lemas 2.3 y 2.4). El mismo argumento
sirve para $G$, y lo escribimos porque el paper no lo dice en esta forma.

Sea $\iota : G \to \mathbb R^3/\mathbb Z^3$, $\iota(a,b,c) = (a/3,\ b/3,\ c/9)$. Es un
homomorfismo inyectivo. Para $R \subseteq [0,1)^3$ reducible y $\alpha \in \mathbb R^3$
sea $S_\alpha = \{g \in G : \alpha + \iota(g) \in R\}$.

- *$S_\alpha$ es reducible.* Para $x, y, z \in G$,
  $2(\alpha + \iota(y)) - (\alpha + \iota(x)) - (\alpha + \iota(z)) = \iota(2y - x - z)$,
  que es $0$ si y solo si $2y = x + z$ en $G$. Entonces $g \mapsto \alpha + \iota(g)$
  manda cada subconjunto finito de $S_\alpha$ biyectivamente a un subconjunto finito de
  $R$, y manda puntos medios a puntos medios. Como todo subconjunto finito no vacío de
  $R$ tiene un punto que no es punto medio, lo mismo vale en $S_\alpha$.
- *Algún $S_\alpha$ es grande.* Si $R$ es medible y $\alpha$ es uniforme en $[0,1)^3$,
  cada $\alpha + \iota(g)$ es uniforme, así que $\mathbb E|S_\alpha| = |G| \operatorname{vol} R$.

Luego $\operatorname{vol} R \le M(G)/|G|$ para todo $R$ medible reducible.

### Paso 2: $M(G) \ge 26$

Certificado `data/reducible/Z3xZ3xZ9_26.json` (lo encontró Kissat sobre la codificación
SAT), comprobado por `reducible/verify.py` desde la definición.

### Paso 3: $M(G) \le 26$

Sea $H = \{x \in G : 3x = 0\} = \mathbb Z/3 \times \mathbb Z/3 \times 3\mathbb Z/9$, que es
isomorfo a $(\mathbb Z/3)^3$, y sean $C_i = \{(a,b,c) : c \equiv i \pmod 3\}$ sus tres
clases.

1. Si $S \subseteq G$ es reducible, cada $S \cap C_i$ es reducible, y trasladado a $H$ es
   un subconjunto reducible de $(\mathbb Z/3)^3$: tiene a lo sumo 9 puntos y es un cap
   (Elsholtz–Roth, Proposición 7.2(a)). Un conjunto reducible de 27 puntos tendría
   entonces **un cap de 9 puntos en cada clase**.
2. Si $x + z = 2y$ con $x \ne z$, mirando la última coordenada módulo 3 las clases
   $i, j, k$ de $x, z, y$ cumplen $i + j \equiv 2k$: o las tres coinciden o las tres son
   distintas. Dentro de un cap no hay ternas, así que en una unión de tres caps los
   únicos puntos medios son los de ternas con un punto en cada clase.
3. `reducible/slices.cpp` recorre $A_0$ sobre representantes de los caps de 9 puntos de
   $C_0$ bajo las traslaciones por $H$ y los automorfismos de $G$ (preservan $H$ y la
   relación $x + z = 2y$): hay 2106 caps de 9 puntos y 2 órbitas. Para cada $A_0$ y cada
   uno de los 2106 caps $A_1$ de $C_1$, construye $A_2 \subseteq C_2$ punto por punto,
   manteniendo $A_0 \cup A_1 \cup A_2$ reducible (la propiedad es monótona). Ningún
   $A_2$ llega a 9 puntos.

Salida: `data/reducible/logs/slices_K27.log`.

### Paso 4: de $M(G) = 26$ a $M((\mathbb Z/9)^3) \le 225$

Este paso es un argumento, no un cómputo.

Sea $\Gamma = (\mathbb Z/9)^3$ y $H = \{x \in \Gamma : 3x = 0\} = (3\mathbb Z/9)^3
\cong (\mathbb Z/3)^3$. El cociente $Q = \Gamma/H$ es $(\mathbb Z/3)^3$, así que las 27
clases de $H$ son los puntos del espacio afín $AG(3,3)$.

Sea $S \subseteq \Gamma$ reducible y $s_q = |S \cap (\text{clase } q)|$ para $q \in Q$.

- $s_q \le 9$: una clase es un trasladado de $H$, las traslaciones preservan la
  reducibilidad y $M(3,3) = 9$.
- Si $\{q, q+t, q+2t\}$ es una recta de $Q$ ($t \ne 0$), entonces
  $s_q + s_{q+t} + s_{q+2t} \le 26$. En efecto, la unión de esas tres clases es una
  clase del subgrupo $K_t$, la preimagen de $\{0, t, 2t\}$. $K_t$ tiene 81 elementos;
  contiene a $H$, que es toda la 3-torsión de $\Gamma$, así que su 3-torsión es
  $H \cong (\mathbb Z/3)^3$; y no es $H$, así que tiene un elemento de orden 9. Un grupo
  abeliano de orden 81 con 3-torsión $(\mathbb Z/3)^3$ es
  $\mathbb Z/3 \times \mathbb Z/3 \times \mathbb Z/9 = G$. Luego $S$ cortado con esa
  clase, trasladado a $K_t$, es un reducible de $G$ y tiene a lo sumo 26 puntos.

Sea $F = \{q : s_q = 9\}$. Una recta contenida en $F$ sumaría 27, así que $F$ no contiene
ninguna recta. En $AG(3,3)$ las rectas tienen 3 puntos, o sea que $F$ es un cap y
$|F| \le 9$. Entonces

$$|S| = \sum_q s_q \le 9|F| + 8(27 - |F|) = 216 + |F| \le 225 .$$

Con el paso 1 aplicado a $\Gamma \subset \mathbb R^3/\mathbb Z^3$ (por
$\iota(a,b,c) = (a/9, b/9, c/9)$), $v_3 \le 225/729$.

No sabemos si 225 se alcanza; es solo una cota. El mismo conteo sobre
$\mathbb Z/3 \times \mathbb Z/9 \times \mathbb Z/9$ (cociente $AG(2,3)$, caps de a lo
sumo 4 puntos) da $M \le 4 \cdot 9 + 5 \cdot 8 = 76$, o sea $76/243 \approx 0.3128$, peor.

### Comprobaciones

- **Fuerza bruta aparte.** `reducible/slices_check.cpp` no usa automorfismos ni búsqueda
  incremental: toma $A_0$ módulo traslaciones por $H$ (78 clases) y prueba todas las
  ternas $(A_0, A_1, A_2)$ de caps de 9 puntos, $78 \cdot 2106^2 \approx 3.5 \cdot 10^8$,
  con la reducibilidad comprobada desde la definición sobre el conjunto completo.
  Resultado: 345948408 ternas, ninguna reducible
  (`data/reducible/logs/slices_check_K27.log`, unos 35 minutos con 3 hilos). Como
  control positivo, el programa confirma antes que el certificado de 26 puntos es
  reducible y que ninguna extensión a 27 puntos lo es.
- **Controles de `slices`.** Con $K = 26$ encuentra un conjunto de 26 puntos (o sea que
  no descarta de más), y ese conjunto pasa `verify.py`.
- **SAT.** `reducible/sat_v3.py` recalcula en Python las 78 clases de $A_0$ y, para
  cada una, le pasa a Kissat la codificación general de `ordgen.py` con $A_0$ fijo y
  cláusulas redundantes que dicen que las otras dos clases son caps de 9 puntos. Las
  78 dan UNSATISFIABLE (`data/reducible/logs/sat_v3_K27.log`, unos 15 minutos con 7
  procesos). No guardamos pruebas DRAT, así que esto confía en Kissat. La misma
  codificación sin fijar $A_0$ encuentra conjuntos de 24, 25 y 26 puntos en segundos
  y no terminó para 27 en 45 minutos.

### En qué descansa

- **El paso 3.3 (ninguna terna de caps de 9 puntos es reducible)** tiene cuatro
  comprobaciones: `slices.cpp`, `slices_check.cpp` y la vía SAT, escritas por la misma
  sesión, y un buscador del revisor externo, sin código del repo, que probó las
  345 948 408 ternas con el mismo resultado ([issue 8](https://github.com/alejandrogiu/erdos-142/issues/8)).
  Todas usan la reducción a tres caps de 9 puntos (puntos 1 y 2 del paso 3).
- **Los pasos 1 y 4** son argumentos nuestros, no cómputos. El revisor externo los
  rehízo a mano y no encontró errores; no hay otra verificación.
- En la Proposición 7.2(a) de Elsholtz–Roth para el punto 1 del paso 3 (reducible en
  $\mathbb F_3^d$ equivale a cap), y en el valor 9 del cap máximo de $AG(3,3)$, que
  `bfs` recalcula.

### Qué no dice sobre $v_4$

Por el Corolario 7.6 de Elsholtz–Roth, $v_4 \le v_3$. Con la cota nueva eso da
$v_4 \le 25/81 \approx 0.309$, que es **peor** que el $20/81 \approx 0.247$ publicado:
este resultado no mejora nada en dimensión 4.
La cota de $v_4$ que sí mejora la publicada está en [v4-cota.md](v4-cota.md) y sale
de otro cómputo.

## Por qué este grupo

Para acotar $v_3$ hace falta un subgrupo finito de rango 3 del toro de dimensión 3. Con
$(\mathbb Z/3)^3$ sale $1/3$. $G$ es la unión de tres clases de $(\mathbb Z/3)^3$, así
que $M(G) \le 27$ es gratis y la pregunta es si las tres pueden ser máximas a la vez.
No pueden, y eso se propaga a $(\mathbb Z/9)^3$ por el paso 4.

## Lo que no intentamos

- Bajar de 225 en $(\mathbb Z/9)^3$: haría falta más información sobre qué ternas de
  tamaños $(s_q, s_{q+t}, s_{q+2t})$ son posibles, o el valor de
  $M(\mathbb Z/3 \times \mathbb Z/9 \times \mathbb Z/9)$ (243 puntos).
- El análogo en dimensión 4 ($v_4 \le 20/81$ publicado): pide decidir si tres caps de
  20 puntos de $AG(4,3)$ pueden convivir en $(\mathbb Z/3)^3 \times \mathbb Z/9$.
- El análogo en dimensión 2 daría, en el mejor caso, mejoras chicas: con $M(5,2) = 10$ y $M(7,2) = 19$ las
  clases tienen muchos más puntos y se gana menos de 0.01.
