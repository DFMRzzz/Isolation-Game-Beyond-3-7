import itertools,sys,unittest
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'src'))
from construct import check_skeleton, decorate,load,parameters,path,recover_ports,subcubic

def deg(n,e):
    d=[0]*n
    for u,v in e:d[u]+=1;d[v]+=1
    return d

class Core(unittest.TestCase):
    def test_parameters(self):
        assert [parameters(n) for n in (292,293,315)]==[(6,22),(10,9),(7,22)]
        for n in range(293,20000):
            h,s=parameters(n)
            assert h>=7 and 105*(h-4)>=n
            assert 10*h+3*s-(3*n+6)//7==h//7>=1
    def test_port_recovery(self):
        for F in [path(7),[(0,x) for x in range(1,7)],[(0,1),(0,2),(1,3),(1,4),(2,5),(5,6)]]:
            n,e,p=decorate([6,3,3,4,3,3,4],F)
            assert len(e)==n-1 and recover_ports(n,e)==(p,sorted(F))
            # Check unlabelled recovery after reversing all labels.
            e2=[tuple(sorted((n-1-u,n-1-v))) for u,v in e]
            p2,f2=recover_ports(n,e2)
            assert p2==sorted(n-1-u for u in p)
            assert f2==sorted(tuple(sorted((6-u,6-v))) for u,v in F)
    def test_subcubic_subfamily(self):
        for q in range(1,10):
            n,e=subcubic(q)
            assert n==61*q+30 and len(e)==n-1 and max(deg(n,e))<=3
            check_skeleton(n,e)
    def test_archives(self):
        for name,N,E,m in [('tree23',23,22,1),('minimum-degree-two30',30,38,2),
               ('tree161',161,160,1),('minimum-degree-two161',161,202,2)]:
            n,e=load(Path(__file__).resolve().parents[1]/'data'/f'{name}.edges')
            assert (n,len(e),min(deg(n,e)))==(N,E,m)
if __name__=='__main__':unittest.main()
