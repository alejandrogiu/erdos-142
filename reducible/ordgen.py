"""General order-encoding CNF for group Z/m1 x ... x Z/md: reducible set with >= K points.
usage: ordgen.py m1,m2,.. K out.cnf [nosym]"""
import sys, itertools
from pysat.card import CardEnc, EncType
mods=[int(t) for t in sys.argv[1].split(",")]; K=int(sys.argv[2]); out=sys.argv[3]
d=len(mods); pts=list(itertools.product(*[range(m) for m in mods])); idx={p:i for i,p in enumerate(pts)}; n=len(pts)
B=lambda i:i+1
ov={}; nv=n
for u in range(n):
    for v in range(u+1,n): nv+=1; ov[(u,v)]=nv
O=lambda u,v: ov[(u,v)] if u<v else -ov[(v,u)]
cls=[]
for u,v,w in itertools.combinations(range(n),3):
    cls.append([-O(u,v),-O(v,w),O(u,w)]); cls.append([-O(w,v),-O(v,u),O(w,u)])
dbl={}
for y in range(n): dbl.setdefault(tuple((2*c)%m for c,m in zip(pts[y],mods)),[]).append(y)
for x in range(n):
    for z in range(x+1,n):
        s=tuple((a+b)%m for a,b,m in zip(pts[x],pts[z],mods))
        for y in dbl.get(s,[]):
            if y==x or y==z:
                o=z if y==x else x
                cls.append([-B(y),-B(o),O(y,o)])
            else:
                cls.append([-B(x),-B(y),-B(z),O(y,x),O(y,z)])
cls+=CardEnc.atleast(lits=[B(i) for i in range(n)],bound=K,top_id=nv,encoding=EncType.seqcounter).clauses
if len(sys.argv)<5:
    cls.append([B(0)])
    for v in range(1,n): cls.append([O(0,v)])
nv=max(abs(l) for c in cls for l in c)
with open(out,"w") as f:
    f.write(f"p cnf {nv} {len(cls)}\n")
    for c in cls: f.write(" ".join(map(str,c))+" 0\n")
print(out,nv,len(cls))
