from fractions import Fraction as F
from functools import cache
from math import floor, ceil

def check(n, E):
    N = [{i} for i in range(n)]
    for i,j in E:
        N[i].add(j)
        N[j].add(i)
    masks = {sum(1<<k for k,(i,j) in enumerate(E) if i in A or j in A)
             for A in N}
    def pick(vals, upper):
        l, r = max(vals), 2+min(vals)
        assert l < r
        q = 1
        while True:
            a, b = floor(q*l)+1, ceil(q*r)-1
            if a <= b:
                return F(b if upper else a, q)
            q *= 2
    @cache
    def rec(R):
        if not R:
            return F(0), F(0), 0, 0, 0, 0, 0, 0
        y = [rec(T) for T in {R & ~m for m in masks if m & R}]
        x = pick([g[0] for g in y], False)
        z = pick([g[1] for g in y], True)
        d = 1+min(g[3] for g in y)
        s = 1+max(g[2] for g in y)
        sm = 1+max(g[4] for g in y)
        dm = min(sm, 1+min(g[5] for g in y))
        dp = 1+min(g[7] for g in y)
        sp = max(dp, 1+max(g[6] for g in y))
        assert (dm,sm,dp,sp)==(floor(x),ceil(x),floor(z),ceil(z))
        assert dm<=d<=dp and sm<=s<=sp
        return x,z,d,s,dm,sm,dp,sp
    v = rec((1<<len(E))-1)
    print(n, str(v[0]), str(v[1]), v[2:], rec.cache_info().misses)
    return v

for n in (6,7):
    check(n, [(i,(i+1)%n) for i in range(n)])
check(7, [(i,i+1) for i in range(6)])
def two(p,q):
    E=[(0,1),(1,2),(2,3)]
    n=4
    for root,k in ((0,p),(3,q)):
        for _ in range(k):
            a=n
            E.extend([(root,a),(a,a+1),(a+1,a+2),(a+2,a)])
            n+=3
    check(n,E)
two(1,1)
two(1,2)
two(1,3)
two(2,2)
two(2,3)

# The chapter's three tiny labelled graphs. The larger repeat is checked
# by the proved disjoint-price formula; no product graph search is needed.
if __name__ == '__main__':
    A=[(0,1),(0,2),(0,3),(1,4)]
    B=[(0,1),(0,3),(1,2),(2,4)]
    C=[(0,1),(0,2),(1,3)]
    c=check(4,C)
    assert c[:4]==(F(3,2),F(3,2),1,2)
    for X,p,w in [(A,F(3,2),3),(B,F(7,4),4)]:
        assert check(5,X)[:4]==(p,p,1,2)
        u=check(9,X+[(i+5,j+5) for i,j in C])
        assert u[:4]==(p+c[0],p+c[1],3,w)
        assert 4*u[0]==4*u[1]==(12 if X==A else 13)
    print("PASS composition-nine")
