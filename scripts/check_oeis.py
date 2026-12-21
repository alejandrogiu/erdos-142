#!/usr/bin/env python3
"""Recompute r_k(N) exactly for small N and compare with the OEIS b-files in data/oeis.

r_k(N) = largest size of a subset of {1..N} with no non-trivial k-term arithmetic
progression (A003002..A003005 for k = 3..6).  Each value is the optimum of an integer
programme solved to proven optimality with OR-tools CP-SAT.  Read-only: nothing under
data/ is written.

usage: check_oeis.py [NMAX]   (default 40)
"""
import sys, os
from ortools.sat.python import cp_model

HERE = os.path.dirname(os.path.abspath(__file__))
OEIS = {3: "b003002.txt", 4: "b003003.txt", 5: "b003004.txt", 6: "b003005.txt"}

def load(k):
    vals = {}
    for line in open(os.path.join(HERE, "..", "data", "oeis", OEIS[k])):
        line = line.strip()
        if line and not line.startswith("#"):
            n, a = line.split()[:2]
            vals[int(n)] = int(a)
    return vals

def r(k, N):
    model = cp_model.CpModel()
    b = [model.NewBoolVar(f"b{i}") for i in range(N + 1)]
    model.Add(b[0] == 0)
    for a in range(1, N + 1):
        for d in range(1, (N - a) // (k - 1) + 1):
            model.Add(sum(b[a + j * d] for j in range(k)) <= k - 1)
    model.Maximize(sum(b))
    s = cp_model.CpSolver()
    s.parameters.num_workers = 4
    if s.Solve(model) != cp_model.OPTIMAL:
        raise RuntimeError(f"r_{k}({N}) not solved to optimality")
    return int(round(s.ObjectiveValue()))

def main():
    nmax = int(sys.argv[1]) if len(sys.argv) > 1 else 40
    bad = 0
    for k in (3, 4, 5, 6):
        known = load(k)
        ours = [r(k, N) for N in range(1, nmax + 1)]
        mism = [(N, ours[N - 1], known[N]) for N in range(1, nmax + 1) if ours[N - 1] != known[N]]
        bad += len(mism)
        print(f"k={k}: N=1..{nmax} recomputed, {len(mism)} mismatches with OEIS {OEIS[k]} (which lists N up to {max(known)})")
        print("   ", " ".join(map(str, ours)))
        for t in mism:
            print("    MISMATCH N=%d ours=%d oeis=%d" % t)
    sys.exit(1 if bad else 0)

if __name__ == "__main__":
    main()
