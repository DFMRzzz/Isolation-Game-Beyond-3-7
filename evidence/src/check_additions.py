"""Small, exact corroborating checks; launch from any directory."""
from fractions import Fraction as F
from functools import cache
from itertools import combinations
from pathlib import Path
from math import comb
import argparse

ROOT = Path(__file__).resolve().parents[1]
def isolated(parts):
    es, cn = [], 0
    for n in parts:
        es += [(i,i+1) for i in range(cn,cn+n-1)]
        cn += n
    nei = [{i} for i in range(cn)]
    for a,b in es:
        nei[a].add(b); nei[b].add(a)
    hits = {sum(1<<i for i,(a,b) in enumerate(es) if a in s or b in s) for s in nei}
    @cache
    def ds(r):
        if not r:return (0,0)
        children=[ds(t) for t in {r & ~m for m in hits if r&m}]
        return 1+min(s for d,s in children),1+max(d for d,s in children)
    return ds((1<<len(es))-1)

def h100(blocks, padding):
    es=set()
    def edge(a,b): es.add(tuple(sorted((a,b))))
    for j in range(blocks):
        base=100*j
        for i in range(3):
            a=base+3*i
            edge(a,a+1); edge(a+1,a+2); edge(a,base+9)
            for k in range(4):edge(a+2,base+10+4*i+k)
        for i in range(13):
            for arm in range(2):
                u=base+22+6*i+3*arm
                edge(base+9+i,u);edge(u,u+1);edge(u+1,u+2);edge(u,u+2)
    for j in range(blocks-1):
        edge(100*j+9,100*(j+1)+9)
    tail=[100*(blocks-1)+9,*range(100*blocks,100*blocks+padding),9]
    for a,b in zip(tail,tail[1:]):edge(a,b)
    return sorted(es)

def growth():
    # Integer Taylor checks for the explicit rate and the rooted rate.
    coeff=(1,3,9,18,25,24,14,4)
    x=F(1,8)
    p=sum(c*x**i for i,c in enumerate(coeff)); dp=sum(i*c*x**(i-1) for i,c in enumerate(coeff) if i)
    assert p*p-F(97,5)*x > F(1,1000) and 0<2*p*dp-F(97,5)<F(3,10)
    x=F(1000,11001); a=F(107,500)
    u=1+a; v=(u*u+1+x*x)/2; w=(v*v+1+x*x)/2; b=u*v*w
    f=b*b+1+3*x*x-2*a/x
    df=2*b*(v*w+u*u*w+u*u*v*v)-2/x
    assert f>F(3,2000) and F(-3,500)<df<0
    r=(1,1)
    for _ in range(3):
        q=[0]*(2*len(r)-1)
        for i,a in enumerate(r):
            for j,b in enumerate(r):q[i+j]+=a*b*comb(i+j,i)
        r=tuple(x//2 if i else x for i,x in enumerate(q))
    assert r[1:]==(1,3,9,27,75,180,315,315)

def main():
    t=argparse.ArgumentParser()
    t.add_argument('--h100-edges',nargs=2,type=int,metavar=('BLOCKS','PADDING'))
    a=t.parse_args()
    if a.h100_edges:
        h,r=a.h100_edges
        assert h>=3 and 0<=r<100
        print(h*100+r)
        for i,j in h100(h,r):print(i,j)
        return
    for p,v in [([4,4],(3,3)),([9,9],(7,7)),([5,4],(3,4))]:
        assert isolated(p)==v
        print('exact',p,v)
    for h,r in [(3,0),(4,99)]:
        n=100*h+r; es=h100(h,r); adj=[set() for _ in range(n)]
        for i,j in es:adj[i].add(j);adj[j].add(i)
        assert min(map(len,adj))==2 and max(map(len,adj))==7
        reached={0}; s=[0]
        while s:
            for j in adj[s.pop()]-reached:reached.add(j);s.append(j)
        assert len(reached)==n
        print('H100 chain/cycle generator',n,len(es), 'delta=2 Delta=7')
    growth()
    print('growth arithmetic: 9.7 and 11.001 strict rational tangent checks passed')
if __name__=='__main__':main()
