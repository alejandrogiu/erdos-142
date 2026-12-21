"""SAT cross-check of M(Z/3 x Z/3 x Z/9) <= 26, independent of slices.cpp.

A 27-point reducible set has a 9-point cap in the coset C_0 = {c = 0 mod 3}.  Up to
translation by H = {3x = 0} there are 78 such caps (recomputed here in Python).  For each
one, the CNF of ordgen.py (27 points, no symmetry breaking) plus unit clauses fixing the
set on C_0 goes to Kissat, with redundant clauses saying that the other two cosets
hold 9-point caps.  All 78 must be UNSATISFIABLE.

usage: sat_v3.py base.cnf kissat tmpdir [jobs]
  base.cnf = output of `ordgen.py 3,3,9 27 base.cnf nosym`
"""
import itertools, subprocess, sys, os, tempfile
from concurrent.futures import ThreadPoolExecutor
base, kissat, outdir = sys.argv[1:4]
jobs = int(sys.argv[4]) if len(sys.argv) > 4 else 4
mods = (3, 3, 9)
pts = list(itertools.product(*[range(m) for m in mods]))
idx = {p: i for i, p in enumerate(pts)}
C0 = [p for p in pts if p[2] % 3 == 0]
def add(p, q): return tuple((a + b) % m for a, b, m in zip(p, q, mods))
def is_cap(S):
    S = list(S)
    return not any(add(x, z) == add(y, y) for y in S for x, z in itertools.combinations(S, 2) if y != x and y != z)
caps = []
def grow(ch, start):
    if len(ch) == 9: caps.append(frozenset(ch)); return
    for t in range(start, 27):
        if 27 - t < 9 - len(ch): break
        y = C0[t]
        if all(add(x, z) != add(y, y) and add(x, y) != add(z, z) and add(z, y) != add(x, x) for x, z in itertools.combinations(ch, 2)):
            grow(ch + [y], t + 1)
grow([], 0)
assert all(is_cap(S) for S in caps[:50])
seen, reps = set(), []
for S in caps:
    if S in seen: continue
    reps.append(S)
    for h in C0: seen.add(frozenset(add(p, h) for p in S))
print(f"9-point caps of C_0: {len(caps)}, translation classes: {len(reps)}", flush=True)
lines = open(base).read().split("\n")
hdr = lines[0].split(); nv, nc = int(hdr[2]), int(hdr[3])
body = "\n".join(lines[1:]).rstrip("\n") + "\n"
# Redundant clauses that help the solver: each coset of H holds a cap (Elsholtz-Roth,
# Prop. 7.2(a)) with exactly 9 points (27 points in total, at most 9 per coset).
from pysat.card import CardEnc, EncType
extra = []
for k in (1, 2):
    Ck = [p for p in pts if p[2] % 3 == k]
    for x, z in itertools.combinations(Ck, 2):
        for y in Ck:
            if y != x and y != z and add(x, z) == add(y, y):
                extra.append([-(idx[x] + 1), -(idx[y] + 1), -(idx[z] + 1)])
    enc = CardEnc.atleast(lits=[idx[p] + 1 for p in Ck], bound=9, top_id=nv, encoding=EncType.seqcounter)
    extra += enc.clauses; nv = max(nv, enc.nv)
body += "".join(" ".join(map(str, c)) + " 0\n" for c in extra); nc += len(extra)
def run(k):
    S = reps[k]
    fd, f = tempfile.mkstemp(dir=outdir, prefix=f"class{k}_", suffix=".cnf")
    with os.fdopen(fd, "w") as o:
        o.write(f"p cnf {nv} {nc + 27}\n{body}")
        for p in C0: o.write(f"{(idx[p] + 1) if p in S else -(idx[p] + 1)} 0\n")
    r = subprocess.run([kissat, "-q", f], capture_output=True, text=True).stdout
    os.remove(f)
    return k, r.split("\n")[0]
bad = 0
with ThreadPoolExecutor(jobs) as ex:
    for k, res in ex.map(run, range(len(reps))):
        print(f"class {k}: {' '.join(''.join(map(str, p)) for p in sorted(reps[k]))}: {res}", flush=True)
        bad += res != "s UNSATISFIABLE"
print("ALL UNSATISFIABLE" if not bad else f"{bad} classes not UNSATISFIABLE")
