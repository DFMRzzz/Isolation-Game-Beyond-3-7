"""Controls separating coverage, legality, and exact aggregation."""
from fractions import Fraction
from math import floor, ceil
from functools import cache

def model(n,edges):
    nei=[{i} for i in range(n)]
    for u,v in edges:nei[u].add(v);nei[v].add(u)
    masks=[sum(1<<i for i,(a,b) in enumerate(edges) if a in s or b in s) for s in nei]
    @cache
    def ds(R):
        if not R:return (0,0)
        z=[ds(T) for T in {R&~c for c in masks if R&c}]
        return 1+min(s for d,s in z),1+max(d for d,s in z)
    return masks,ds,(1<<len(edges))-1

path=[(0,1),(1,2),(2,3),(3,4)]
m,ds,R=model(5,path)
assert ds(R)==(1,2)
after=R&~m[3]
assert after==1                         # select 4 in one-based labels
assert after&m[2]                       # 3 already covered, still legal
assert after&~m[2]==0                    # isolated 1 can remain white
assert R&~m[2]==0                        # unchanged dark start at midpoint
j,ext,full=model(7,path)                  # append two isolates
assert ext(full)==ds(R) and j[5]==j[6]==0
a,b=Fraction(3,2),Fraction(7,4)
assert (floor(a+b),ceil(a+b))==(3,4)
assert (floor(a)+floor(b),ceil(a)+ceil(b))==(2,4)
print('PASS legal covered vertex, isolated vertices, both starts and round-after-sum')
