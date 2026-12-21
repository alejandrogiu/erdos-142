"""kissat output + moduli -> removal-order certificate (peeling), printed as JSON."""
import sys, itertools, json
mods=[int(t) for t in sys.argv[1].split(",")]
lits=[]; sat=False
for l in open(sys.argv[2]):
    sat = sat or l.strip()=='s SATISFIABLE'
    if l.startswith('v '): lits+= [int(t) for t in l.split()[1:]]
if not sat: sys.exit(f"{sys.argv[2]}: no 's SATISFIABLE' line, so there is no model to convert")
pts=list(itertools.product(*[range(m) for m in mods])); n=len(pts)
S=[pts[i-1] for i in lits if 0<i<=n]
def ismid(y,T):
    T=list(T)
    for a in range(len(T)):
        for b in range(a+1,len(T)):
            if all((T[a][j]+T[b][j]-2*y[j])%mods[j]==0 for j in range(len(mods))): return True
    return False
rem=set(S); order=[]
while rem:
    y=next((y for y in sorted(rem) if not ismid(y,rem)),None)
    assert y is not None, "not reducible"
    order.append(list(y)); rem.discard(y)
print(json.dumps({"moduli":mods,"removal_order":order}))
print(len(order), file=sys.stderr)
