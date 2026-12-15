from functools import cache
import time
Q=1<<22
def solve(A,E,H,cap=28000,trace=False,mark=(),prefix=()):
 # f at host, hero node t>0 not f
 n=len(A);N=[0]*n
 assert all(0<=x<128 for x in A) and len(set(H))==len(H)
 for i,j in E:N[i]|=1<<j;N[j]|=1<<i
 cnt=0;tic=time.monotonic()
 def bits(w):
  while w:
    b=w&-w;yield b.bit_length()-1;w-=b
 @cache
 def forest(t):
  assert n==10
  t=sum(sorted(t[i:i+3]for i in (0,3,6)),())+t[9:]
  U=sum((x&1)<<i for i,x in enumerate(t))
  a=[];z=0
  for i,x in enumerate(t):
   if x&1 and not x>>11 and not x&12 and not U&N[i]:x&=~1
   if not x&1:
    z+=((x>>4)&127)*(Q//2)
    x&=~2035
   a.append(x)
  V=sum((x&1)<<i for i,x in enumerate(a))
  L=sum((1<<i)for i,x in enumerate(a)if x or N[i]&V)
  dn=up=z
  while L:
   B=L&-L;todo=B
   while todo:
    b=todo&-todo;todo-=b;i=b.bit_length()-1
    r=N[i]&L&~B
    if not a[i]&1:r&=V
    B|=r;todo|=r
   ti=tuple(x if B>>i&1 else 0 for i,x in enumerate(a))
   v,w=value(ti)
   dn+=v;up+=w;L^=B
  return dn,up
 def opts(t):
  U=sum((x&1)<<i for i,x in enumerate(t))
  for i,x in enumerate(t):
   f=x>>11;g=(x>>4)&127;b=(x>>2)&3
   if x&2:yield 'P',i,1,t[:i]+(x&~1,)+t[i+1:]
   if f or b or x&1 or U&N[i]:
    u=list(t);u[i]=x&2034
    for j in bits(N[i]):u[j]&=~1
    yield 'V',i,1+f,tuple(u)
   if f:
    yield 'F',i,1,t[:i]+((x-2048)&~1,)+t[i+1:]
    yield 'A',i,0,t[:i]+(x-2048+16,)+t[i+1:]
   if g:
    yield 'G',i,1,t[:i]+((x-16)&~1,)+t[i+1:]
    yield 'B',i,0,t[:i]+((x-16)|2,)+t[i+1:]
   if b:yield 'T',i,0,t[:i]+((x-4)&~1,)+t[i+1:]
 @cache
 def value(t):
  nonlocal cnt
  cnt+=1
  if cnt>cap:raise OverflowError()
  out=[(k*Q+d,k*Q+s)for m,i,k,u in opts(t)for d,s in[forest(u)]]
  R=[]
  for r in (0,1):
   a=min(q[r]for q in out);b=max(q[r]for q in out);lo=b-Q;hi=a+Q
   assert lo<hi,(lo,hi,t)
   y=Q
   while y:
    L=lo//y+1;D=(hi-1)//y
    if L<=D:
     R.append((D if r else L)*y);break
    y//=2
   else:raise OverflowError
  return tuple(R)
 M=sum(A)+len(H);V=7*sum(A)+6*len(H)+n
 t=tuple((x<<11)+(i not in mark)+8*(i in H)for i,x in enumerate(A))
 try:
  for choice,index in prefix:
   assert choice in ('A','T','B')
   t=next(u for m,i,k,u in opts(t) if m==choice and i==index)
   M-=.5
  dn,up=forest(t)
  D=dn/Q+2*M;S=up/Q+2*M
  print(V,D,S,23*D-10*V,cnt,round(time.monotonic()-tic,3),flush=True)
  if trace:
   children = {}
   for m,i,k,u in opts(t):
    vals = [z/Q+2*M+k-1 for z in forest(u)]
    print(m,i,vals)
    ch = (m, i%3 if i<9 else i)
    if ch in children: assert children[ch]==vals
    children[ch] = vals
   seq = [children[k] for k in (('V',0),('V',1),('V',2),('F',2),('A',2),('V',9),('T',9))]
   aim = [43,42.5,42,41.75,41.75,41.75,42] if mark else [43,42.75,42.375,41.875,41.75,41.75,42]
   assert seq == [[x,x] for x in aim] and len(children)==7
  return D,S
 except OverflowError:print('CAP',V,cnt,flush=True)

A=[0,0,4]*3+[0];E=[(j,j+1) for j in (0,1,3,4,6,7)]+[(i,9) for i in (0,3,6)];H=[9]
assert solve(A,E,H,mark=(9,),trace=True)==(43.5,43.5)
assert solve(A,E,H,trace=True)==(43.5,43.5)
# Reconstruct every real edge, including both far vertices of each triangle.
def graph(h, r):
 assert (h>=3 and 0<=r<=99) or (h in (1,2) and r==0)
 base=[(j,j+1) for j in (0,1,3,4,6,7)]+[(i,9) for i in (0,3,6)]
 base += [(2+3*i,10+4*i+s) for i in range(3) for s in range(4)]
 a=22
 for c in range(9,22):
  for _ in range(2):
   base += [(c,a),(a,a+1),(a+1,a+2),(a+2,a)]
   a+=3
 assert a==100
 edges=[(100*j+v,100*j+w) for j in range(h) for v,w in base]
 Z=[100*j+9 for j in range(h)]
 if h>=2: edges+=list(zip(Z,Z[1:]))
 if h>=3:
  way=[Z[-1]]+list(range(100*h,100*h+r))+[Z[0]]
  edges+=list(zip(way,way[1:]))
 n=100*h+r
 nb=[set() for _ in range(n)]
 for v,w in edges:
  assert w not in nb[v] and v!=w
  nb[v].add(w); nb[w].add(v)
 assert min(map(len,nb))==2 and max(map(len,nb))==(7 if h>=3 else 4+h)
 seen={0}; stack=[0]
 while stack:
  for v in nb[stack.pop()]:
   if v not in seen: stack.append(v); seen.add(v)
 assert len(seen)==n
 return edges
for h,r in [(1,0),(2,0),(3,0),(3,99)]: print('graph',h,r,len(graph(h,r)))
if __name__=='__main__':
 import sys
 if len(sys.argv)>1:
  h,r=int(sys.argv[1]),int(sys.argv[2])
  with open(sys.argv[3],'w',encoding='utf8') as out:
   for a,b in graph(h,r): print(a,b,file=out)

