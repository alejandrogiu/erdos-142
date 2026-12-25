#!/usr/bin/env python3
"""Independent recount of the n = 3 table of tricaps19.cpp, from the definition.

Shares nothing with tricaps19.cpp: the caps of AG(3,3) are enumerated here, the group
G_u = H x {0,1,2} with 3g = u is built explicitly ((h,k) + (h',k') = (h + h' + [k+k' >= 3] u,
k + k' mod 3)), and each set is peeled with the definition (y is a midpoint if x + z = 2y
for distinct x, z in the set), not with the sum rule of Lema A.

For u in argv[1:] (default 1 11) it counts the reducible sets (A0, A1, A2) with
  I   : A0 = K, |A1| = 9, |A2| = 8      II : A0 = K, |A1| = 8, |A2| = 9
  III : A1 = K, |A0| = 8, |A2| = 9
where u is in A2 and u is not a midpoint in the whole set.
"""
import itertools, os, sys
from multiprocessing import Pool

N = 27
V = list(itertools.product(range(3), repeat=3))                # index = v0 + 3 v1 + 9 v2
IDX = {(a, b, c): a + 3 * b + 9 * c for a, b, c in V}
vec = {i: v for v, i in IDX.items()}
def add(x, y): return IDX[tuple((p + q) % 3 for p, q in zip(vec[x], vec[y]))]
def neg(x): return IDX[tuple(-p % 3 for p in vec[x])]

def caps(size):
    out = []
    def rec(S, start):
        if len(S) == size: out.append(frozenset(S)); return
        for y in range(start, N):
            if all(neg(add(a, b)) != y and neg(add(a, y)) not in S for a in S for b in S if a < b) and \
               all(neg(add(a, y)) not in S for a in S):
                # y is not collinear with any two points of S
                if all(neg(add(a, y)) != b for a in S for b in S):
                    rec(S + [y], y + 1)
    rec([], 0)
    return out

def group(u):
    """midpoint table: for each element y of G_u, the bitmasks of pairs {x, z} with x + z = 2y."""
    el = [(h, k) for k in range(3) for h in range(N)]          # element index = h + 27 k
    def gadd(p, q):
        h = add(p[0], q[0]); k = p[1] + q[1]
        if k >= 3: h = add(h, u); k -= 3
        return (h, k)
    pairs = [[] for _ in el]
    for i, x in enumerate(el):
        for j, z in enumerate(el):
            if i < j:
                s = gadd(x, z)
                for m, y in enumerate(el):
                    if gadd(y, y) == s: pairs[m].append((1 << i) | (1 << j))
    return pairs

def reducible(S, pairs):
    changed = True
    while changed and S:
        changed = False
        X = S
        while X:
            y = (X & -X).bit_length() - 1; X &= X - 1
            if not any(S & m == m for m in pairs[y]): S &= ~(1 << y); changed = True
    return S == 0

def work(arg):
    u, case, chunk = arg
    pairs = group(u); pu = pairs[u + 54]; cnt = 0; tot = 0
    for A0, A1 in chunk:
        base = sum(1 << h for h in A0) | sum(1 << (h + 27) for h in A1)
        for A2 in (C8u if case == 0 else C9u)[u]:
            S = base | sum(1 << (h + 54) for h in A2)
            tot += 1
            if any(S & m == m for m in pu): continue           # u must not be a midpoint
            if reducible(S, pairs): cnt += 1
    return tot, cnt

C9 = caps(9); C8 = caps(8)
K = frozenset(int(x) for x in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'data', 'caps', 'AG33_cap9.txt')).read().split())
assert K in C9
us = [int(a) for a in sys.argv[1:]] or [1, 11]
C8u = {u: [c for c in C8 if u in c] for u in us}; C9u = {u: [c for c in C9 if u in c] for u in us}

if __name__ == '__main__':
    print(f"9-caps of AG(3,3): {len(C9)}; 8-caps: {len(C8)}")
    with Pool() as pool:
        for u in us:
            for case, name in enumerate(["I", "II", "III"]):
                firsts = [(K, c) for c in C9] if case == 0 else [(K, c) for c in C8] if case == 1 else [(c, K) for c in C8]
                res = pool.map(work, [(u, case, firsts[i::64]) for i in range(64)])
                print(f"u = {u}, case {name}: sets with u in A2 {sum(r[0] for r in res)}, reducible with u removed first {sum(r[1] for r in res)}", flush=True)
