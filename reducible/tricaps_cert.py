"""Turn the example printed by tricaps (H-coordinates and u) into a removal-order
certificate for Z/3^(n-1) x Z/9, printed as JSON.

usage: tricaps_cert.py n u "a a a | b b b | c c c"
Point i of H = (Z/3)^n has digits i = v0 + 3 v1 + 9 v2 + ...; A_k sits in the coset H + k g.
A linear map L of H with L(u) = e_n is applied, and h in A_k becomes
((L h)_1, ..., (L h)_{n-1}, 3 (L h)_n + k).
"""
import sys, itertools, json
n, u = int(sys.argv[1]), int(sys.argv[2])
sets = [[int(t) for t in part.split()] for part in sys.argv[3].split("|")]
dig = lambda i: [(i // 3 ** j) % 3 for j in range(n)]
uv = dig(u)
piv = next(j for j, c in enumerate(uv) if c)
# basis: e_j (j != piv) and u last; L = inverse of the matrix with these columns
cols = [[int(i == j) for i in range(n)] for j in range(n) if j != piv] + [uv]
inv = {tuple(sum(cols[j][i] * w[j] for j in range(n)) % 3 for i in range(n)): w for w in itertools.product(range(3), repeat=n)}
assert len(inv) == 3 ** n
mods = [3] * (n - 1) + [9]
pts = []
for k, A in enumerate(sets):
    for h in A:
        w = inv[tuple(dig(h))]
        pts.append(tuple(w[:n - 1]) + (3 * w[n - 1] + k,))
def ismid(y, T):
    return any(all((x[j] + z[j] - 2 * y[j]) % mods[j] == 0 for j in range(n)) for x, z in itertools.combinations([t for t in T if t != y], 2))
rem, order = set(pts), []
while rem:
    y = next((y for y in sorted(rem) if not ismid(y, rem)), None)
    if y is None: sys.exit("not reducible")
    order.append(list(y)); rem.discard(y)
print(json.dumps({"moduli": mods, "removal_order": order}))
