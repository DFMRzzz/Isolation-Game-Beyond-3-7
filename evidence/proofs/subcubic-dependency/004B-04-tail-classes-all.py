from itertools import combinations,product
from collections import Counter
from functools import cache
import json
def check(r,m):
 k=r+m
 types=(2,)*r+(3,)*m
 ids=[]; tot=0; E=[]
 for size in types:
  p=tuple(range(tot,tot+size));ids.append(p)
  E.extend(zip(p,p[1:]));tot+=size
 counted=set();samples={};c=Counter()
 for sk in combinations(list(combinations(range(k),2)),k-1):
  reach={0}
  for _ in range(k):
   for i,j in sk:
    if i in reach or j in reach:reach.update((i,j))
  if len(reach)!=k:continue
  for ends in product(*(tuple(product(ids[i],ids[j])) for i,j in sk)):
   e=list(E); A=[set() for _ in range(tot+2*len(sk))]
   for pos,(a,b) in enumerate(ends):
    w,y=tot+2*pos,tot+2*pos+1;e.extend([(w,a),(w,b),(w,y)])
   for a,b in e:A[a].add(b);A[b].add(a)
   if any(len(x)>3 for x in A):continue
   def canonical(v,p):
    col='W' if v<tot else ('R' if (v-tot)%2 else 'B')
    return col+'('+''.join(sorted(canonical(w,v) for w in A[v] if w!=p))+')'
   key=min(canonical(v,-1) for v in range(len(A)))
   if key in counted:continue
   counted.add(key)
   masks=[sum(1<<i for i,w in enumerate(E) if set(w)&(a|{v})) for v,a in enumerate(A)]
   @cache
   def g(r):
    if not r:return 0,0
    opt=[g(r&~a) for a in masks if r&a]
    return (1+min(s for d,s in opt),1+max(d for d,s in opt))
   R=(1<<len(E))-1
   # Remaining edge mask reconstructed by actual support-leaf moves.
   full=(1<<len(e))-1
   setup=list(range(tot+1,len(A),2))
   for v in setup:
    M=sum(1<<i for i,x in enumerate(e) if set(x)&(A[v]|{v}))
    assert full&M;full&=~M
   assert R==full
   d,s=g(R);g.cache_clear()
   B=4*(k-1)
   # if a blue joins two P3 endpoints and each P3 has no other blue, two net arms
   if r==0 and m==2 and all(a in (ids[0][0],ids[0][-1],ids[1][0],ids[1][-1]) for a in ends[0]):B+=2
   slack=8*tot+B-18*s
   c[d,s,slack]+=1
   samples.setdefault((d,s,slack),(e,setup,ends))
   if not slack:print("zero-all",r,m,d,s,ends,e,flush=True)
   assert slack>=0
   if not slack and d<s:
    L=len(E)
    Ms=tuple(m&R for m in masks)
    @cache
    def pair(rs):
     if not rs:return 0,0
     moves=[pair(rs&~m) for m in (*Ms,*(x<<L for x in Ms)) if rs&m]
     return 1+min(b for a,b in moves),1+max(a for a,b in moves)
    y=pair(R|(R<<L))
    print('paired weak',r,m,d,s,ends,y,pair.cache_info().currsize,flush=True)
    pair.cache_clear()
 print(r,m,len(counted),sorted(c.items()),flush=True)
 for h,data in sorted(samples.items()):
  if h[-1]==0:print('tight',json.dumps(dict(P2=r,P3=m,D=h[0],S=h[1],edges=data[0],history=data[1],endpoints=data[2])),flush=True)
for case in ((0,2),(0,4),(1,2),(2,0)):check(*case)
