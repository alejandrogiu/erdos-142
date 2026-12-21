#!/usr/bin/env python3
"""Independent check of a reducibility certificate (shares no code with the search).

A subset S of (Z/mZ)^d is reducible (Elsholtz-Roth, arXiv:2611.40206, Definition 2.1)
if its points can be removed one at a time so that no removed point is, at the moment
of its removal, a mid-point of the set still present; y is a mid-point of S if there
are distinct x, z in S with x + z = 2y.

A certificate is a JSON file {"m": m, "d": d, "removal_order": [[...], ...]}.
The check is by brute force over all pairs, straight from the definition.

usage: verify.py cert.json [cert2.json ...]
"""
import json, sys

def check(cert):
    m, d, order = cert["m"], cert["d"], [tuple(p) for p in cert["removal_order"]]
    assert all(len(p) == d and all(0 <= c < m for c in p) for p in order), "bad point"
    assert len(set(order)) == len(order), "repeated point"
    for i, y in enumerate(order):
        present = order[i:]                      # y and everything removed later
        two_y = tuple((2 * c) % m for c in y)
        for a in range(len(present)):
            for b in range(a + 1, len(present)):
                x, z = present[a], present[b]    # distinct points
                if tuple((x[j] + z[j]) % m for j in range(d)) == two_y:
                    raise AssertionError(f"{y} is the mid-point of {x} and {z} when removed")
    return m, d, len(order)

if __name__ == "__main__":
    for path in sys.argv[1:]:
        m, d, size = check(json.load(open(path)))
        print(f"OK  {path}: reducible subset of (Z/{m})^{d} with {size} points, density {size / m ** d:.5f}")
