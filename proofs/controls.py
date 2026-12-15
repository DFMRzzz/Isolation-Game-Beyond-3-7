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
   for m,i,k,u in opts(t):print(m,i,[z/Q+2*M+k-1 for z in forest(u)])
  return D,S
 except OverflowError:print('CAP',V,cnt,flush=True)

if __name__=='__main__':
 from itertools import combinations
 C=[(0,2),(2,3),(3,1),(1,4),(4,5),(5,0)]
 for f,g,want in [(1,2,16.75),(2,2,20),(2,3,23),(3,3,26),(1,4,22.75)]:
  assert solve([f,g,0,0,0,0],C,[4,5])==(want,want)
 for r,want in [(0x6443,12.5),(0x3883,12.5),(0x2709,13)]:
  E=[e for i,e in enumerate(combinations(range(6),2))if r>>i&1]
  assert solve([0]*6,E,[0,1,2,3])==(want,want)
 A=[2,2,0,0,0,0];H=[4,5]
 assert solve(A,C,H,mark=(2,3))==(20,20)
 C=C+[(3,6),(6,7)]
 assert solve(A+[0,0],C,H,mark=(7,),trace=True)==(20.375,20.375)
 assert solve(A+[0,0],C,H,mark=(7,),prefix=[('A',1)],trace=True)==(18.5,18.5)
 A=[2,0,3,0,0,0,0]
 E=[(0,1),(2,3),(3,4),(0,5),(5,6),(6,2)]
 assert solve(A,E,[5,6],mark=(1,))==(23.5,23.5)
 assert solve(A,E,[5,6],mark=(1,4))==(23.125,23.125)
