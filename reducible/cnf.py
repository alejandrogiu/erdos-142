#!/usr/bin/env python3
"""DIMACS encoding of: "(Z/m)^2 (m an odd prime) has a reducible subset with >= K points
whose addition order starts with the origin and then the given points".

Used as a second, independent method next to bfs.cpp (different program, different
algorithm: a SAT solver refutes the formula).

Variables  b_x      : x belongs to S
           o_{u,v}  : u comes before v in a total order of all points (u < v by index)
Clauses    transitivity of the order;
           for distinct x, z and y with x + z = 2y:  b_x & b_y & b_z -> o_{y,x} or o_{y,z}
              (y, if it is a mid-point of x and z, was added before one of them);
           at least K of the b_x (sequential counter);
           every line has at most (m+1)/2 points of S (implied by reducibility, Elsholtz-
              Roth Prop. 7.1; added only to help the solver);
           the prefix points are in S and precede every other point, in the given order.

usage: cnf.py m K out.cnf  x1,y1  x2,y2 ...      (prefix after the origin)
"""
import sys, itertools
from pysat.card import CardEnc, EncType

def main():
    m, K, out = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    prefix = [tuple(int(t) for t in a.split(",")) for a in sys.argv[4:]]
    assert m % 2 == 1 and all(m % q for q in range(2, m)), "m must be an odd prime"
    pts = [(x, y) for x in range(m) for y in range(m)]
    idx = {p: i for i, p in enumerate(pts)}
    n = len(pts)
    inv2 = (m + 1) // 2
    B = lambda i: i + 1
    ovar, nv = {}, n
    for u in range(n):
        for v in range(u + 1, n):
            nv += 1; ovar[(u, v)] = nv
    O = lambda u, v: ovar[(u, v)] if u < v else -ovar[(v, u)]
    cls = []
    for u, v, w in itertools.combinations(range(n), 3):
        cls.append([-O(u, v), -O(v, w), O(u, w)])
        cls.append([-O(w, v), -O(v, u), O(w, u)])
    for x in range(n):
        for z in range(x + 1, n):
            y = idx[((pts[x][0] + pts[z][0]) * inv2 % m, (pts[x][1] + pts[z][1]) * inv2 % m)]
            cls.append([-B(x), -B(y), -B(z), O(y, x), O(y, z)])
    cls += CardEnc.atleast(lits=[B(i) for i in range(n)], bound=K, top_id=nv, encoding=EncType.seqcounter).clauses
    cap, seen = (m + 1) // 2, set()
    for a in pts:
        for v in pts:
            if v != (0, 0):
                line = frozenset(idx[((a[0] + t * v[0]) % m, (a[1] + t * v[1]) % m)] for t in range(m))
                if line not in seen:
                    seen.add(line)
                    for sub in itertools.combinations(sorted(line), cap + 1):
                        cls.append([-B(i) for i in sub])
    done = []
    for p in [(0, 0)] + prefix:
        j = idx[p]
        cls.append([B(j)])
        for v in range(n):
            if v != j and v not in done:
                cls.append([O(j, v)])
        done.append(j)
    nv = max(abs(l) for c in cls for l in c)
    with open(out, "w") as f:
        f.write(f"p cnf {nv} {len(cls)}\n")
        for c in cls:
            f.write(" ".join(map(str, c)) + " 0\n")
    print(f"{out}: {nv} variables, {len(cls)} clauses")

if __name__ == "__main__":
    main()
