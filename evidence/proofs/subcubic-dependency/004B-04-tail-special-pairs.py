# Independent tail check: direct red-free white/blue graph; skeleton shapes fixed by order <=4.
from itertools import product
from collections import Counter
from functools import cache
def shapes(k):
 yield tuple((i,i+1) for i in range(k-1))
 if k==4: yield ((0,1),(0,2),(0,3))
def layouts(k,r,P):
 if r==0:yield (3,)*k
 elif r==2:yield (2,2)
 elif r==1:
  for j in (0,1):
   d=[3]*k;d[j]=2;yield tuple(d)
def code(A,W):
 def rooted(u,p):
  return ('w' if W>>u&1 else 'b')+'(' + ''.join(sorted(rooted(v,u) for v in A[u] if v!=p))+')'
 return min(rooted(u,-1) for u in range(len(A)))
def solve(A,W,two=None):
 n=len(A)
 Q=tuple(sum(1<<i for i in a) for a in A)
 if two is not None:
  B,R=two
  Q+=tuple(sum(1<<i for i in a)<<n for a in B);W|=R<<n
 N=tuple(q|1<<i for i,q in enumerate(Q))
 def bits(r):
  while r:
   v=r&-r;r^=v;yield v.bit_length()-1
 @cache
 def val(r):
  if not r:return 0,0
  z=[]
  for t in N:
   q=r&~t
   if q==r:continue
   q=sum(1<<i for i in bits(q) if Q[i]&q)
   z.append(val(q))
  return 1+min(b for a,b in z),1+max(a for a,b in z)
 return val(W)
def build(r,m):
 k=r+m;ret={}
 for sk in shapes(k):
  for lengths in layouts(k,r,sk):
   seg=[];n=0
   for length in lengths:
    seg.append(tuple(range(n,n+length)));n+=length
   Pairs=[tuple(product(seg[a],seg[b])) for a,b in sk]
   for ends in product(*Pairs):
    A=[set() for _ in range(n+k-1)]
    def link(a,b):A[a].add(b);A[b].add(a)
    for s in seg:
     for a,b in zip(s,s[1:]):link(a,b)
    for j,(a,b) in enumerate(ends):
     link(a,n+j);link(b,n+j)
    if any(len(x)>3 for x in A):continue
    W=(1<<n)-1;key=code(A,W)
    ret[key]=(A,W)
 return ret
cases=((0,2),(0,4),(1,2),(2,0))
rcount=Counter();HOT=[];DOUBLE=None
for r,m in cases:
 objs=build(r,m);hist=Counter();zero=[]
 for key,(A,W) in objs.items():
  n=W.bit_count();V=8*n+4*(r+m-1)
  if r==0 and m==2 and all(len(A[i])<3 for i in range(n)):
   # Single connector, both selected endpoints must have white degree 1.
   if all(len(A[j])==2 for j in A[n]):V+=2
  ds=solve(A,W); slack=V-18*ds[1];hist[(*ds,slack)]+=1;assert slack>=0
  if not slack:
   if ds[0]<ds[1]:
    pp=solve(A,W,(A,W));HOT.append((r,m,key,A,W,ds[1]))
    assert max(pp)<=2*ds[1]-1
    rcount['hot']+=1
   else:
    pp=None;rcount['cold']+=1
    if (r,m)==(0,2):DOUBLE=(A,W)
   zero.append((key,ds,pp))
 print((r,m),len(objs),sorted(hist.items()),flush=True)
 for row in sorted(zero):print('zero',row,flush=True)
print(dict(rcount))
assert rcount=={'cold':4,'hot':6}

from itertools import combinations_with_replacement
for i,j in combinations_with_replacement(range(len(HOT)),2):
 r,m,k,A,W,s=HOT[i];rr,mm,kk,B,R,ss=HOT[j]
 ds=solve(A,W,(B,R));print("hot-pair",i,j,(r,m),(rr,mm),ds,"limit",s+ss-1,flush=True)
 assert max(ds)<=s+ss-1
for i,(r,m,k,A,W,s) in enumerate(HOT):
 ds=solve(A,W,DOUBLE);print("double+hot",i,(r,m),ds,"D limit",s+2,flush=True)
 assert ds[0]<=s+2
