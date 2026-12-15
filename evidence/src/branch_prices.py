"""Exact independent uncompressed-edge check for fixed forest test positions.

The only reductions are original rooted-tree automorphisms and splitting
components that cannot share a move's hit mask. All arithmetic is integer.
"""
from functools import cache

Q=1<<22
def calc(edges,n,premark=(),root=0):
    adj=[[] for _ in range(n)]
    for a,b in edges:
        adj[a].append(b);adj[b].append(a)
    sons=[() for i in range(n)]
    def types(v,p):
        z=sorted((types(w,v),w) for w in adj[v] if w!=p)
        sons[v]=z
        return tuple(t for t,w in z)
    types(root,-1)
    order=[]; blocks=[]
    def walk(v):
        group=[]
        old=None
        for t,w in sons[v]:
            if group and old!=t:
                if len(group)>1:blocks.append(group)
                group=[]
            start=len(order);order.append((v,w));walk(w)
            group.append((start,len(order)-start));old=t
        if len(group)>1:blocks.append(group)
    walk(root)
    assert len(order)==len(edges)
    inc=[0]*n
    for i,(a,b) in enumerate(order):inc[a]|=1<<i;inc[b]|=1<<i
    hits=[]
    for v in range(n):
        m=inc[v]
        for w in adj[v]:m|=inc[w]
        hits.append(m)
    hits=tuple(set(hits))
    conf=[0]*len(edges)
    for m in hits:
        h=m
        while h:
            b=h&-h;h-=b;conf[b.bit_length()-1]|=m
    def norm(r):
        for g in blocks:
            mask=(1<<g[0][1])-1
            parts=sorted((r>>s)&mask for s,_ in g)
            for z,(s,k) in zip(parts,g):r=(r&~(mask<<s))|(z<<s)
        return r
    @cache
    def val(r):
        if val.cache_info().misses>900000:raise RuntimeError("fixed verification cap")
        if not r:return 0
        a=r; split=[]
        while a:
            h=b=a&-a
            while h:
                x=h&-h;h-=x
                y=conf[x.bit_length()-1]&a&~b
                b|=y;h|=y
            a^=b;split.append(b)
        if len(split)>1:return sum(val(norm(x)) for x in split)
        out=[val(a) for a in {norm(r&~m) for m in hits if m&r}]
        lo=max(out);hi=2*Q+min(out)
        step=Q
        while step:
            x=(lo//step+1)*step
            if x<hi:return x
            step//=2
        raise ArithmeticError("precision or model")
    r=(1<<len(edges))-1
    for v in premark:r&=~inc[v]
    return val(norm(r))

def graph(bridge=2,arms=(3,3)):
    es=[];n=1
    def path(x,k):
        nonlocal n
        for _ in range(k):es.append((x,n));x=n;n+=1
        return x
    r=path(0,bridge)
    for x,(p,q) in [(0,arms),(r,(3,3))]:
        path(x,1); w=path(x,2);path(w,1); v=path(w,1);path(v,p);path(v,q)
    return es,n,[]

def board(shape,entrance):
    es=[];mark=[];n=1
    def path(x,k,weak=False):
        nonlocal n
        for _ in range(k):es.append((x,n));x=n;n+=1
        if weak:es.append((x,n));mark.append(n);n+=1
        return x
    def add(x,shape):
        for s in shape:
            if isinstance(s,tuple):add(path(x,3),s)
            else:path(x,s,s!=3)
    path(0,entrance,True);add(0,shape)
    return es,n,mark

if __name__=="__main__":
    import sys
    for j,want in ((2,9*Q),(7,23*Q//2)):
        inp=graph(j);p=calc(*inp);assert p==want
        print("white bridge",j,"order",inp[1],"price",p/Q)
    if '--boards' in sys.argv:
        k=(1,1);d=(k,1);f=(k,k);u=(3,1);w=(3,k);l=(3,3)
        A=[k,d,f,u,w,l,(1,u),(3,u),(3,d),(2,k),(1,d),(k,d),(d,d)]
        assert [8*calc(*board(z,2)) for z in A]==[Q*i for i in (15,28,40,22,34,28,31,38,44,29,38,50,62)]
        assert [16*calc(*board(z,1)) for z in (k,d,f,u,w)]==[Q*i for i in (28,48,64,31,60)]
        print("18 root/closure boards accepted")
