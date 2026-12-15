"""An exact remaining-edge minimax and its finite recurrence certificate."""
import argparse,gzip,json
from pathlib import Path
from construct import load

def masks(n,edges):
    kill=[0]*n
    adj=[{v} for v in range(n)]
    for a,b in edges: adj[a].add(b);adj[b].add(a)
    for v in range(n):
        kill[v]=sum(1<<i for i,(a,b) in enumerate(edges) if a in adj[v] or b in adj[v])
    return kill

def main():
    p=argparse.ArgumentParser()
    p.add_argument('edges');p.add_argument('certificate')
    args=p.parse_args()
    n,edges=load(args.edges)
    kill=masks(n,edges)
    full=(1<<len(edges))-1
    vals={0:(0,0)}
    def visit(x):
        if x in vals:return vals[x]
        cc={x&~k for k in kill if x&k}
        ys=[visit(y) for y in cc]
        val=1+min(s for d,s in ys),1+max(d for d,s in ys)
        vals[x]=val;return val
    d,s=visit(full)
    rows=[[x,*ds] for x,ds in sorted(vals.items())]
    action=[[i,full&~k] for i,k in enumerate(kill) if full&k]
    obj={'format':1,'root':full,'values':[d,s],'states':rows,
         'root_actions':{'D':action,'S':action}}
    with Path(args.certificate).open('wb') as raw:
        with gzip.GzipFile(fileobj=raw,mode='wb',mtime=0,filename='') as out:
            out.write(json.dumps(obj,separators=(',',':')).encode('ascii'))
    print(f'D={d} S={s} states={len(vals)} full_root_actions={len(action)}')
if __name__=='__main__':main()
