"""Independent certificate checking: no solver code is called."""
import argparse,gzip,json
from construct import load

def fail(msg):
    raise SystemExit(f'REJECT: {msg}')

def main():
    p=argparse.ArgumentParser()
    p.add_argument('edges');p.add_argument('certificate');a=p.parse_args()
    n,E=load(a.edges)
    with gzip.open(a.certificate,'rt',encoding='ascii') as fp: obj=json.load(fp)
    if obj.get('format')!=1:fail('unknown format')
    full=(1<<len(E))-1
    if obj.get('root')!=full:fail('root mask does not match graph')
    inc=[0]*n
    for j,(u,v) in enumerate(E):
        inc[u]|=1<<j;inc[v]|=1<<j
    clear=inc.copy()
    for u,v in E:
        clear[u]|=inc[v];clear[v]|=inc[u]
    expected=[[i,full^ (full&z)] for i,z in enumerate(clear) if full&z]
    for who in ('D','S'):
        if obj['root_actions'][who]!=expected:fail(f'missing or wrong legal {who} root branch')
    vals={}
    for x,d,s in obj['states']:
        if x in vals or not 0<=x<=full or not isinstance(d,int) or not isinstance(s,int):
            fail('duplicate or invalid state')
        vals[x]=(d,s)
    if vals.get(0)!=(0,0):fail('terminal value')
    todo=[full];seen={full}
    for x in todo:
        if x not in vals:fail('missing reachable state')
        if not x:continue
        cs={x^(x&z) for z in clear if x&z}
        if not cs or any(y>=x or y not in vals for y in cs):fail('missing or invalid successor')
        d,s=vals[x]
        if d!=min(vals[y][1]+1 for y in cs) or s!=max(vals[y][0]+1 for y in cs):
            fail('minimax recurrence mismatch')
        for y in cs-seen:seen.add(y);todo.append(y)
    if seen!=set(vals):fail('certificate includes unreachable rows')
    if list(vals[full])!=obj['values']:fail('declared value mismatch')
    print(f'ACCEPT D={vals[full][0]} S={vals[full][1]} states={len(seen)}')
if __name__=='__main__':main()
