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

Nada de lo que hay en este PR es nuevo.

## Reproducir

```sh
pip install -r requirements.txt
make check        # no escribe nada bajo data/
```

`make check` recalcula $r_k(N)$ para $N = 1,\dots,40$ y $k = 3,4,5,6$ (160 valores,
cada uno resuelto a optimalidad probada con CP-SAT) y falla si alguno difiere de OEIS.
El corte en $N = 40$ es por tiempo de cómputo (unos segundos); OEIS llega a $N = 211$
($k=3$), 142 ($k=4$), 115 ($k=5$) y 147 ($k=6$), y esos valores no los recalculamos.
