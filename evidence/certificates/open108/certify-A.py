"""Assemble the frozen D-upper certificate and independently verify the move orbits."""
from pathlib import Path
import argparse, hashlib, re, subprocess

N=108
base=Path(__file__).resolve().parent
source=base/"108-005-OPEN.edges"
assert hashlib.sha256(source.read_bytes()).hexdigest()=="a4d6ac157cf0a8df5d19f9aa98f621e5a747e87dd065c72965dcc24d33fd2816"
es=[tuple(map(int,line.split())) for line in source.read_text().splitlines()[1:]]
idx={e:j for j,e in enumerate(es)}
full=(1<<len(es))-1
neighbors=[{v} for v in range(N)]
for u,v in es:neighbors[u].add(v);neighbors[v].add(u)
hit=[sum(1<<j for j,(a,b) in enumerate(es) if a in n or b in n) for n in neighbors]

def has(r,a,b):return (r>>idx[tuple(sorted((a,b)))])&1
def rose(r,c,a,flip):
    b,d=(a+2,a+1) if flip else (a+1,a+2)
    return (has(r,c,a),has(r,a,b),has(r,b,d),has(r,a,d))

def map_side(r,t,f,g):
    p={v+f:v+g for v in (0,1,23,24,25)}
    def shape(mask,off,root,c):
        c+=off
        return (has(mask,off+root,c),tuple(sorted(min(rose(mask,c,a,0),rose(mask,c,a,1)) for a in (c+1,c+4))))
    for root,groups in ((0,((2,),(9,16))),(23,((26,),(33,40,47)))):
        for group in groups:
            A=sorted(group,key=lambda c:shape(r,f,root,c))
            B=sorted(group,key=lambda c:shape(t,g,root,c))
            for a,b in zip(A,B):
                assert shape(r,f,root,a)==shape(t,g,root,b)
                a+=f;b+=g;p[a]=b
                la=sorted((a+1,a+4),key=lambda x:min(rose(r,a,x,0),rose(r,a,x,1)))
                lb=sorted((b+1,b+4),key=lambda x:min(rose(t,b,x,0),rose(t,b,x,1)))
                for x,y in zip(la,lb):
                    p[x]=y
                    flip=rose(r,a,x,0)!=rose(t,b,y,0)
                    assert rose(r,a,x,0)==rose(t,b,y,flip)
                    p[x+1]=y+1+flip;p[x+2]=y+2-flip
    return p

def apply(R,p):
    out=0
    for j,(a,b) in enumerate(es):
        if R>>j&1:out|=1<<idx[tuple(sorted((p[a],p[b])))]
    return out

def iso(R,Q):
    for g in (0,54):
        try:
            p=map_side(R,Q,0,g)|map_side(R,Q,54,54-g)
            assert len(p)==108 and len(set(p.values()))==108
            assert apply(full,p)==full and apply(R,p)==Q
            return p
        except (AssertionError,KeyError):pass
    raise AssertionError("unverified canonical duplicate")

def lines(name):return (base/name).read_text().splitlines()
rowpat=re.compile(r"^D(\d+) S(\d+) representative=(\d+) F\(D,45\)=(NO|YES|UNKNOWN)")
fixedpat=re.compile(r"^D(\d+) S(\d+) D(\d+) (?:DIRECT )?F\(S,44\)=(NO|YES|UNKNOWN)")
directpat=re.compile(r"^D(\d+) S(\d+) DIRECT F\(D,45\)=(NO|YES|UNKNOWN)")
rows=[]; reps=[]; rerun=[]
for d in (2,9):
    r=full&~hit[d]
    rep={}
    proofs={}
    for l in lines(f"D{d}-leaf-bound.log"):
        q=rowpat.match(l)
        if q:
            _,u,u0,z=q.groups()
            u,u0=int(u),int(u0);rep[u]=u0
            if u==u0 and z=="NO":proofs[u0]=(None,"bounded-direct")
    assert set(rep)=={v for v in range(N) if r&hit[v]}
    for fn in ("D2-D9-focused.log","D2-D9-last-reply.log"):
        for l in lines(fn):
            q=directpat.match(l)
            if q:
                d0,u,z=q.groups();u=int(u);d0=int(d0)
                if z=="NO" and d0==d:proofs[u]=(None,fn)
                if z=="NO" and d0==2 and u==9 and d==9:
                    assert (full&~hit[2]&~hit[9])==(r&~hit[2])
                    proofs[2]=(None,"D2-D9-focused.log; actual residual identical")
    for fn in ("D2-D9-response.log",f"D{d}-fixed56.log"):
        for l in lines(fn):
            q=fixedpat.match(l)
            if q:
                d0,u,w,z=q.groups()
                if int(d0)==d and z=="NO":proofs[int(u)]=(int(w),fn)
    assert set(proofs)==set(rep.values()) and len(rep)==106
    for u0,(w,why) in sorted(proofs.items()):
        reps.append((d,u0,"-" if w is None else w,why))
        rerun.append((d,u0,w))
    for u,u0 in sorted(rep.items()):
        R,Q=r&~hit[u],r&~hit[u0]
        p=iso(R,Q)
        w,why=proofs[u0]
        if w is None:w0="-"
        else:
            assert Q&hit[w]
            w0=next(v for v in p if p[v]==w)
            assert R&hit[w0] and apply(R&~hit[w0],p)==(Q&~hit[w])
        rows.append((d,u,u0,w0,hashlib.sha256(R.to_bytes(17,"little")).hexdigest(),"F(D,45)=NO"))

def tsv(name,head,rows):
    data="\n".join(["\t".join(head)]+["\t".join(map(str,row)) for row in rows])+"\n"
    (base/name).write_text(data)
tsv("D-upper-representatives.tsv",("D1","S2_rep","D3_if_named","trace"),reps)
tsv("D-upper-all-replies.tsv",("D1","S2_label","S2_rep","D3_transported","R2_sha256_17B_LE","claim"),rows)
print(f"legal reply rows={len(rows)} ; representative proofs={len(reps)} ; named D replies={sum(w!='-' for _,_,w,_ in reps)}")
for d in (2,9):
    k=[row for row in reps if row[0]==d]
    print(f"D{d}: {len(k)} representatives, {sum(w!='-' for _,_,w,_ in k)} named D replies, 0 unknown")
if argparse.ArgumentParser().parse_known_args()[1]==["--replay"]:
    for d,u,w in rerun:
        args=[str(base/"leafcheck007.bin"),str(source),str(d),"270000","5",str(u)]
        if w is not None:args.append(str(w))
        p=subprocess.run(args,capture_output=True,text=True,timeout=8,check=True)
        assert ("DIRECT F(S,44)=NO" if w is not None else "DIRECT F(D,45)=NO") in p.stdout,(d,u,w,p.stdout)
    print("fresh replay accepted every representative proof")

