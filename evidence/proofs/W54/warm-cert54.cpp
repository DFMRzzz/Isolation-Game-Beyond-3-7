// Self-contained under the two supplied unmodified 004 engine source files.
// See REPLAY: create threshold-core.hpp by discarding threshold.cpp main.
#include "threshold-core.hpp"
#include <fstream>
#include <map>
#include <set>

static string hx(Mask m){
    const char* x="0123456789abcdef";string s;
    do{s+=x[unsigned(m&15)];m>>=4;}while(m);
    reverse(s.begin(),s.end());return s;
}
static Mask unhx(const string& s){
    must(!s.empty()&&s.size()<=31,"invalid mask length");
    Mask m=0;
    for(char c:s){
        int n=c>='0'&&c<='9'?c-'0':(c>='a'&&c<='f'?c-'a'+10:-1);
        must(n>=0,"invalid mask digit");m=(m<<4)|n;
    }return m;
}
struct Repair{int v=-1;Mask result=0;};
struct Claim{int d=-1;map<Mask,Repair> repairs;};

struct Certificate {
    BoundGame q;
    map<Mask,Claim> justified;
    set<Mask> rejected,verified;
    size_t accessed=0,unsafe=0,legal=0,transition=0;
    Certificate(int n,const string& es):q(n,es,1800000){}
    vector<Mask> next(Mask r){
        vector<Mask> z;
        for(int v=0;v<q.game.n;++v)if(r&q.game.hits[v])z.push_back(q.game.normalize(r&~q.game.hits[v]));
        sort(z.begin(),z.end());z.erase(unique(z.begin(),z.end()),z.end());return z;
    }
    bool generate(Mask r,int d){
        r=q.game.normalize(r);
        if(justified.contains(r))return true;
        if(rejected.contains(r))return false;
        Claim c{d,{}};++accessed;
        for(Mask a:next(r)){
            if(q.go(a,0,d-1))continue;
            bool ok=false;
            set<Mask> checked;
            for(int w=0;w<q.game.n;++w)if(a&q.game.hits[w]){
                Mask b=q.game.normalize(a&~q.game.hits[w]);
                if(!checked.insert(b).second)continue;
                if(q.go(b,0,d-2) && q.go(b,1,d-1) && generate(b,d-2)){
                    c.repairs[a]={w,b};ok=true;break;
                }
            }
            if(!ok){rejected.insert(r);return false;}
        }
        justified.emplace(r,move(c));return true;
    }
    void emit_rec(Mask r,set<Mask>& seen,ostream& f){
        if(!seen.insert(r).second)return;
        const Claim& c=justified.at(r);
        f<<hx(r)<<'\t'<<c.d;
        for(auto [a,b]:c.repairs)f<<'\t'<<hx(a)<<":"<<b.v<<":"<<hx(b.result);
        f<<'\n';
        for(auto [a,b]:c.repairs)emit_rec(b.result,seen,f);
    }
    void read(istream& f){
        for(string s;getline(f,s);){
            auto v=split(s,'\t');must(v.size()>=2,"claim invalid");
            const Mask r=unhx(v[0]);Claim c{integer(v[1]),{}};
            for(size_t i=2;i<v.size();++i){
                auto x=split(v[i],':');must(x.size()==3,"repair invalid");
                must(c.repairs.emplace(unhx(x[0]),Repair{integer(x[1]),unhx(x[2])}).second,"duplicate move class");
            }
            must(justified.emplace(r,move(c)).second,"duplicate claim");
        }
    }
    void verify(Mask r,int d){
        must(justified.contains(r),"missing claimed state");
        const Claim& c=justified.at(r);must(c.d==d && d>0,"wrong debt");
        if(!verified.insert(r).second)return;
        // Root and EVERY certificate state independently check both values.
        must(q.go(r,0,d) && !q.go(r,0,d+1) && q.go(r,1,d+1) && !q.go(r,1,d+2),"false d,s");
        set<Mask> encountered,danger;
        for(int v=0;v<q.game.n;++v){
            if(!(r&q.game.hits[v]))continue;
            ++legal;Mask a=q.game.normalize(r&~q.game.hits[v]);
            if(!encountered.insert(a).second)continue;
            ++transition;
            if(q.go(a,0,d-1))continue;
            must(q.go(a,0,d-2)&&!q.go(a,1,d),"dangerous D change wrong");
            ++unsafe;danger.insert(a);
            auto k=c.repairs.find(a);must(k!=c.repairs.end(),"no reply after dangerous D");
            const Repair& w=k->second;
            must(0<=w.v&&w.v<q.game.n&&(a&q.game.hits[w.v]),"illegal S reply");
            must(q.game.normalize(a&~q.game.hits[w.v])==w.result,"wrong repaired state");
            verify(w.result,d-2);
        }
        must(c.repairs.size()==danger.size(),"unused repair in certificate");
    }
};
int main(int argc,char** argv){
    try{
        must(argc==4,"usage: warm-cert54 generate|verify numbered-graph.tsv certificate.tsv");
        const string mode=argv[1];
        ifstream in(argv[2]);must(bool(in),"no input");string line;
        must(bool(getline(in,line)),"empty input");auto f=split(line,'\t');
        must(f.size()==4,"id n port edges");
        const int n=integer(f[1]),p=integer(f[2]),d=23;
        must(n==54&&p==1,"unexpected order or port");
        Certificate w(n,f[3]);Mask r=w.q.game.normalize(w.q.game.complete&~w.q.game.incident[p]);
        if(mode=="generate"){
            must(w.q.go(r,0,d)&&!w.q.go(r,0,d+1)&&w.q.go(r,1,d+1)&&!w.q.go(r,1,d+2),"false root outcome");
            must(w.generate(r,d),"root is not recoverable hot");
            ofstream out(argv[3]);must(bool(out),"no output");
            set<Mask> seen;w.emit_rec(r,seen,out);
            cout<<"generated state_count="<<seen.size()<<" searched_hot="<<w.accessed<<" threshold_states="<<w.q.values.size()<<'\n';
        }else{
            must(mode=="verify","unknown mode");
            ifstream file(argv[3]);must(bool(file),"missing certificate");w.read(file);
            w.verify(r,d);must(w.justified.size()==w.verified.size(),"unreachable surplus claims");
            cout<<"PASS n="<<n<<" p="<<p<<" D="<<d<<" S="<<d+1
                 <<" policy_states="<<w.verified.size()<<" original_D_moves="<<w.legal<<" normalized_D_successors="<<w.transition
                 <<" repair_rules="<<w.unsafe<<" threshold_states="<<w.q.values.size()<<" queries="<<w.q.queries<<'\n';
        }
    }catch(const exception& e){cerr<<"FAIL "<<e.what()<<'\n';return 1;}
    catch(Cap&){cerr<<"FAIL computational cap\n";return 2;}
}

