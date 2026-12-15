"""Exact replay of genuinely disjoint unions of the small forest examples."""
import json
from pathlib import Path
from functools import lru_cache
from solve import masks

def values(blocks):
    costs=[]; root=[]
    for g in blocks:
        kill=masks(g['n'],g['edges'])
        desc=(g['n'],tuple(kill))
        costs.append(desc)
        root.append((desc,(1<<len(g['edges']))-1))
    @lru_cache(None)
    def dp(p):
        if not p:return (0,0)
        replies=set()
        for i,(desc,x) in enumerate(p):
            for k in desc[1]:
                if not x&k:continue
                y=x&~k
                new=list(p)
                if y:new[i]=(desc,y)
                else:new.pop(i)
                replies.add(tuple(sorted(new)))
        pairs=[dp(q) for q in replies]
        return (1+min(s for d,s in pairs),1+max(d for d,s in pairs))
    return dp(tuple(sorted(root)))

def main():
    f=Path(__file__).resolve().parents[1]/'data/composition-nine.json'
    d=json.loads(f.read_text())
    for name,parts in {'A':'A','B':'B','C':'C','AC':'AC','BC':'BC','4AC':'AC'*4,'4BC':'BC'*4}.items():
        pair=values([d[n] for n in parts])
        assert list(pair)==d['expected'][name],(name,pair)
        print(name,*pair)
if __name__=='__main__':main()
