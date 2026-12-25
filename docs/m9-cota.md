# $M(9,2)$ y la cota superior de $v_2$

Igual que en [conjuntos-reducibles.md](conjuntos-reducibles.md): esto es sobre los
**límites del método de construcción** de Elsholtz–Roth
([arXiv:2611.40206](https://arxiv.org/abs/2611.40206)), no sobre $r_3(N)$.

## Resultado

**$M(9,2) = 30$**: el mayor subconjunto reducible de $(\mathbb Z/9)^2$ tiene 30 puntos.
Por la Proposición 7.5(b) de Elsholtz–Roth,

$$v_2 \le \frac{30}{81} = \frac{10}{27} \approx 0.3704.$$

El valor publicado es $v_2 \le 2/5$ (Corolario 7.6) y el de este repo era $19/49
\approx 0.3878$ ([conjuntos-reducibles.md](conjuntos-reducibles.md)); la cota inferior
publicada es $0.2943$.

- **$\ge 30$**: certificado `data/reducible/Z9x2_30.json`, que ya estaba en el repo,
  comprobado por `verify.py`.
- **$\le 30$**: búsqueda exhaustiva con `reducible/cosets9.cpp`, descrita abajo.

> **Corrección (25 de diciembre de 2026).** Esto ya estaba publicado cuando lo hicimos:
> ver "Prioridad" en el [README](../README.md) ([Çır2026], 12 de diciembre; da $M(9,2) = 30$ y
> además $v_2 \le 9/25$, mejor que $10/27$). Lo de
> abajo queda como reproducción independiente.

## Por qué ahora sale

En `conjuntos-reducibles.md` quedó anotado que $m = 9$ no era viable: la búsqueda por
niveles de `bfs` crece demasiado. Lo que cambia es usar la estructura de $(\mathbb
Z/9)^2$, igual que en [v3-cota.md](v3-cota.md).

Sea $H = 3(\mathbb Z/9)^2 \cong (\mathbb Z/3)^2$. Tiene 9 clases, y el cociente es otro
$(\mathbb Z/3)^2$.

1. **Cada clase aporta un cap de $AG(2,3)$.** Un subconjunto de una clase de $H$ es
   reducible si y solo si su trasladado a $H$ lo es, y en $H \cong \mathbb F_3^2$
   reducible equivale a cap (Elsholtz–Roth, Proposición 7.2(a)). Un cap de $AG(2,3)$
   tiene a lo sumo 4 puntos. Entonces un conjunto reducible de $K$ puntos tiene
   **déficit** total $\sum_{\text{clases}} (4 - |S \cap \text{clase}|) = 36 - K$.
   El programa no usa la cita: enumera todos los subconjuntos de cada clase con a lo
   sumo 4 puntos y se queda con los reducibles (hay 172: 1, 9, 36, 72 y 54 de tamaños
   0 a 4).
2. **Dónde hay puntos medios.** Si $x + z = 2y$ con $x \ne z$, las clases de $x, z, y$
   son iguales o son tres clases distintas alineadas en el cociente. Hay 12 rectas en el
   cociente; las tres clases de una recta forman una clase de un subgrupo $\mathbb Z/3
   \times \mathbb Z/9$.
3. **Tablas por recta.** Para cada una de las 12 rectas el programa calcula qué ternas
   de elecciones dan una unión reducible (pelando desde la definición).
4. **Búsqueda.** Asigna las 9 clases en profundidad, respetando el déficit y las tablas;
   exige que las uniones parciales sean reducibles (un subconjunto de un reducible es
   reducible) y prueba cada asignación completa desde la definición.

Las tablas y los chequeos parciales solo **descartan** candidatos que contienen un
subconjunto no reducible, así que no pueden perder soluciones; y lo que se acepta al
final se prueba completo.

## Simetría

Solo dos reducciones, las dos por elementos de $\mathrm{Aff}((\mathbb Z/9)^2) = \{x
\mapsto Ax + t\}$, que conservan la reducibilidad:

- Como $K \ge 28$, alguna clase tiene 4 puntos. Una traslación la lleva a $H$. El
  estabilizador de $H$ ($t \in H$) actúa sobre $H$ como $AGL(2,3)$ entero, porque
  $GL(2, \mathbb Z/9) \to GL(2,3)$ es sobreyectivo, y $AGL(2,3)$ es transitivo sobre los
  54 caps de 4 puntos (4 puntos en posición general del plano afín). Entonces $S \cap H$
  es un cap fijo.
- Para la segunda clase, el programa calcula explícitamente los 162 elementos del grupo
  que fijan ese cap y esa clase, y se queda con una elección por órbita (14 de 172).
  Con el argumento `nosym` esta reducción se apaga, para comparar.

## Corridas

`cosets9 K` responde si hay un conjunto reducible con al menos $K$ puntos. Las salidas
están en `data/reducible/logs/cosets9_K*.log`.

| $K$ | elecciones por clase | máximo de asignaciones parciales en un nivel | asignaciones de 9 clases que pasan las tablas | reducibles |
| --- | --- | --- | --- | --- |
| 36 | 54 | 324 | 0 | ninguno |
| 35 | 126 | 15 579 | 0 | ninguno |
| 34 | 162 | 1 326 312 | 0 | ninguno |
| 33 | 171 | 23 317 911 | 0 | ninguno |
| 32 | 172 | 148 615 227 | 486 | ninguno |
| 31 | 172 | 498 637 647 | 1 057 428 | ninguno |

La corrida que da la cota es $K = 31$ (unos 35 minutos en 8 núcleos). Las de $K$ mayor
están implicadas por ella; quedan como control de que el programa responde lo mismo
al achicar el espacio. `make check-m9` repite $K = 32, \dots, 36$ y compara con las
salidas guardadas; `make check-m9 FULL=1` agrega $K = 31$.

## Comprobaciones

- **Control positivo.** Con $K = 30$ el programa encuentra en segundos un conjunto de
  30 puntos (`cosets9_K30.log`), o sea que las tablas y la simetría no descartan los
  conjuntos de 30. Cuál encuentra depende del orden de los hilos, así que esa salida no
  se compara en `make check-m9`.
- **Sin la segunda reducción por simetría.** `cosets9 33 nosym` prueba las 171
  elecciones de la segunda clase en vez de 13 y tampoco encuentra nada
  (`cosets9_K33_nosym.log`). `cosets9 32 nosym` tampoco (`cosets9_K32_nosym.log`),
  con los mismos contadores que obtuvo la revisión. Para $K = 31$ esa corrida no se
  hizo (varias horas): ahí la reducción descansa en el argumento de órbitas.
- **Segundo programa.** La revisión externa (Claude, issue 14) escribió un buscador
  propio en C++, sin código de este repo, con otra prueba de reducibilidad (puntos
  medios por pares) y otra enumeración del estabilizador. Con $K = 31$ no encuentra
  nada, y reproduce contador por contador las salidas de $K = 31, \dots, 36$ y de
  `33 nosym`; con $K = 30$ encuentra un conjunto. Ese programa no está en este repo.
- **Alcance de esa comprobación.** Confirma el cómputo, no es un método distinto:
  usa la misma descomposición en clases y la misma simetría sobre la primera clase.
- **No hay atajo por tamaños.** Las ternas de caps de 4 puntos sobre una recta del
  cociente que son reducibles son 5832 en cada recta (hay reducibles de 12 puntos en
  $\mathbb Z/3 \times \mathbb Z/9$). Con 31 puntos el déficit es 5, así que ningún
  perfil de tamaños por clase se descarta de entrada.
- **SAT: sin resultado.** Kissat sobre la codificación de `ordgen.py 9,9 K` no
  terminó en 100 minutos de CPU ni para $K = 31$ ni para $K = 32$. No hay confirmación
  por SAT.

## En qué descansa

- En `reducible/cosets9.cpp` y en los dos argumentos de simetría de arriba. El cómputo
  fue reproducido por la revisión externa (una IA, no un matemático) con un programa
  propio, y los argumentos rehechos a mano por ella. No hay revisión humana ni
  confirmación por un método distinto.
- En la Proposición 7.5(b) de Elsholtz–Roth para pasar de $M(9,2)$ a $v_2$.
