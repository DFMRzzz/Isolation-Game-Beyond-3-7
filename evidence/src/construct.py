"""Deterministic public graph constructions. Standard library only."""
from collections import deque
from pathlib import Path
import argparse

def save(path, n, edges):
    ed = sorted(tuple(sorted(e)) for e in edges)
    assert len(set(ed)) == len(ed) and all(0 <= a < b < n for a,b in ed)
    Path(path).write_text(f'{n} {len(ed)}\n'+''.join(f'{a} {b}\n' for a,b in ed),encoding='ascii')

def load(path):
    rows=[tuple(map(int,line.split())) for line in Path(path).read_text().splitlines() if line.strip()]
    n,m=rows[0]; edges=rows[1:]
    if n<1 or len(edges)!=m or sorted(set(edges))!=edges or any(not 0<=u<v<n for u,v in edges):
        raise ValueError('expected simple sorted normalized edge list')
    return n,edges

def parameters(n):
    h=n//23
    h-=(h-4*n)%7
    s=(n-23*h)//7
    assert n == 23*h+7*s and 0<=s<=22
    return h,s

def path(h):
    return [(i,i+1) for i in range(h-1)]

def check_skeleton(h, skeleton):
    ed=[tuple(sorted(e)) for e in skeleton]
    if len(ed)!=h-1 or len(ed)!=len(set(ed)) or any(not 0<=u<v<h for u,v in ed):
        raise ValueError('skeleton must be a simple tree on stated vertices')
    adj=[[] for _ in range(h)]
    for u,v in ed: adj[u].append(v); adj[v].append(u)
    seen={0}; pool=[0]
    for v in pool:
        for w in adj[v]:
            if w not in seen: seen.add(w);pool.append(w)
    if len(seen)!=h: raise ValueError('disconnected skeleton')
    return ed

def decorate(centres, skeleton, triangles=False):
    h=len(centres)
    if not h or min(centres)<3: raise ValueError('at least three centres per nonempty block')
    skeleton=check_skeleton(h,skeleton)
    edges=[]; ports=[]; cur=0
    for m in centres:
        port,root=cur,cur+1
        ports.append(port); edges.append((port,root));cur+=2
        for _ in range(m):
            c=cur; cur+=1;edges.append((root,c))
            for _ in range(2):
                a,b,d=cur,cur+1,cur+2;cur+=3
                edges.extend(((c,a),(a,b),(b,d)))
                if triangles: edges.append((a,d))
    edges.extend((ports[u],ports[v]) for u,v in skeleton)
    return cur,sorted(tuple(sorted(e)) for e in edges),ports

def recover_ports(n, edges):
    adj=[[] for _ in range(n)]
    for u,v in edges: adj[u].append(v);adj[v].append(u)
    d=[None]*n
    queue=deque(i for i,row in enumerate(adj) if len(row)==1)
    for i in queue: d[i]=0
    while queue:
        u=queue.popleft()
        for v in adj[u]:
            if d[v] is None: d[v]=d[u]+1;queue.append(v)
    ports=[u for u in range(n) if d[u]==5]; order={u:i for i,u in enumerate(ports)}
    return ports,sorted((order[u],order[v]) for u,v in edges if u in order and v in order)

def subcubic(q):
    if q<1: raise ValueError('positive number of assemblies required')
    edges=[]; cur=0; unused=[]
    def block():
        nonlocal cur
        root=cur;cur+=1; first=None
        for _ in range(2):
            c=cur;cur+=1;edges.append((root,c))
            for _ in range(2):
                a,b,d=cur,cur+1,cur+2;cur+=3
                if first is None: first=a
                edges.extend(((c,a),(a,b),(b,d)))
        return root,first
    for i in range(q):
        gate=cur;cur+=1
        roots=[]
        for _ in range(3):
            root,a=block();edges.append((gate,a));roots.append(root)
        unused.append(roots)
    for i in range(q-1):
        edges.append((unused[i].pop(0),unused[i+1].pop(0)))
    for sockets in unused:
        for root in sockets:
            v,_=block();edges.append((root,v))
    return cur,sorted(tuple(sorted(e)) for e in edges)

def main():
    p=argparse.ArgumentParser()
    p.add_argument('kind',choices=['tree','triangles','subcubic'])
    p.add_argument('order_or_q',type=int)
    p.add_argument('output')
    p.add_argument('--skeleton',help='optional normalized edge file; only for tree/triangles')
    args=p.parse_args()
    n=args.order_or_q
    if args.kind=='subcubic':
        if args.skeleton: p.error('no external skeleton for subcubic')
        N,E=subcubic(n)
        print(f'n={N} upper_degree=3 both_starts_ge={26*n+13}')
    else:
        h,s=parameters(n)
        if h<2:p.error('expected h >= 2')
        F=path(h)
        if args.skeleton:
            H,F=load(args.skeleton)
            if H!=h:p.error('wrong skeleton order')
        N,E,P=decorate([3+s]+[3]*(h-1),F,args.kind=='triangles')
        assert N==n
        if args.kind=='tree':
            assert recover_ports(N,E)==(P,sorted(tuple(sorted(e)) for e in F))
        print(f'n={n} h={h} s={s} both_starts_ge={10*h+3*s} ceil={(3*n+6)//7}')
    save(args.output,N,E)

if __name__=='__main__':main()
