// Q1955-004 seat01. Exact both-turn isolation values for n<=126 trees.
// The key is the set of viable original edges, NOT visible components.
// Optional structural normalization uses only original tree automorphisms.
#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <chrono>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;
using Mask=__uint128_t;
using UInt=uint64_t;
using Steady=chrono::steady_clock;
constexpr int NMAX=126;
static Mask bit(int i){return Mask(1)<<i;}
static Mask loBits(int k){return bit(k)-1;}
static int firstBit(Mask x){return UInt(x)?std::countr_zero(UInt(x)):64+std::countr_zero(UInt(x>>64));}
static UInt mix(UInt x){
    x^=x>>30;x*=0xbf58476d1ce4e5b9ULL;x^=x>>27;x*=0x94d049bb133111ebULL;return x^(x>>31);
}
struct H{
    size_t operator()(Mask x)const{
        return mix(UInt(x)+0x9e3779b97f4a7c15ULL*UInt(x>>64));
    }
};
static vector<string> split(const string& s,char d){
    vector<string> a;
    size_t j=0,i;
    while((i=s.find(d,j))!=string::npos){a.push_back(s.substr(j,i-j));j=i+1;}
    a.push_back(s.substr(j));
    return a;
}
static int integer(const string& s){
    int val=0;
    auto [p,e]=from_chars(s.data(),s.data()+s.size(),val);
    if(e!=errc{}||p!=s.data()+s.size())throw runtime_error("noninteger");
    return val;
}
static void must(bool check,const char* error){if(!check)throw runtime_error(error);}

struct Cap{};
struct Node { uint8_t d,s; };
struct Group {
    array<int,NMAX> shift{};
    int c=0,len=0;
    Mask unshifted=0,affected=0;
};
struct Game{
    int n; bool canon;
    vector<vector<int>> adj;
    vector<pair<int,int>> mapped;
    vector<Group> repeats;
    array<Mask,NMAX> hits{},incident{},conflicts{};
    unordered_map<Mask,Node,H> memo;
    Mask complete=0;
    size_t cap,states=0;
    UInt vArcs=0;
    Game(int nn,const string& table,bool normalization,size_t ceiling)
        :n(nn),canon(normalization),adj(n),cap(ceiling){
        must(n>=3&&n<=NMAX,"order out of range");
        auto edges=split(table,',');must(int(edges.size())==n-1,"edge count for a tree");
        for(const auto& s:edges){
            auto i=split(s,'-');must(i.size()==2,"expected endpoint pair");
            const int u=integer(i[0]),v=integer(i[1]);
            must(0<=u&&0<=v&&u<n&&v<n&&u!=v,"endpoints");
            must(find(adj[u].begin(),adj[u].end(),v)==adj[u].end(),"repeated edge");
            adj[u].push_back(v);adj[v].push_back(u);
        }
        vector<int> order{0},parent(n,-1),size(n,1);
        parent[0]=0;
        for(size_t i=0;i<order.size();++i){
            int u=order[i];
            for(int v:adj[u])if(parent[v]==-1){parent[v]=u;order.push_back(v);}
        }
        must(int(order.size())==n,"connectedness");
        for(int j=n-1;j>0;--j){int v=order[j];size[parent[v]]+=size[v];}
        int centroid=0,best=n+1;
        for(int v=0;v<n;++v){
            int largest=n-size[v];
            for(int u:adj[v])if(parent[u]==v)largest=max(largest,size[u]);
            if(largest<best){best=largest;centroid=v;}
        }
        vector<vector<int>> children(n);
        vector<string> codes(n);
        function<void(int,int)> types=[&](int u,int p){
            for(int v:adj[u])if(v!=p){types(v,u);children[u].push_back(v);}
            sort(children[u].begin(),children[u].end(),[&](int a,int b){
                return tie(codes[a],a)<tie(codes[b],b);
            });
            string& code=codes[u];code="(";
            for(int v:children[u])code+=codes[v];
            code+=')';
        };
        types(centroid,-1);
        function<void(int)> orderEdges=[&](int v){
            Group g;string last;
            auto finish=[&](){if(g.c>=2&&canon)repeats.push_back(g);g=Group{};};
            for(int w:children[v]){
                const int first=int(mapped.size());
                mapped.emplace_back(v,w);
                orderEdges(w);
                const int len=int(mapped.size())-first;
                if(last!=codes[w]){finish();last=codes[w];g.len=len;g.unshifted=loBits(len);}
                g.shift[g.c++]=first;
                g.affected|=g.unshifted<<first;
            }
            finish();
        };
        orderEdges(centroid);
        must(int(mapped.size())==n-1,"bad internal ordering");
        for(int i=0;i<n-1;++i){
            auto [v,u]=mapped[i];incident[u]|=bit(i);incident[v]|=bit(i);
        }
        for(int v=0;v<n;++v){
            hits[v]=incident[v];
            for(int w:adj[v])hits[v]|=incident[w];
        }
        complete=loBits(n-1);
        for(int v=0;v<n;++v) {
            for(Mask r=hits[v];r;r&=r-1)conflicts[firstBit(r)]|=hits[v];
        }
        memo.reserve(4096);
    }
    inline Mask normalize(Mask state) const{
        if(!state)return state;
        for(const Group& g:repeats){
            // Repeat groups are descendant-first. Identical rooted branch
            // codes imply identical traversal layouts of equal-length slices.
            if(g.c==2){
                const Mask l=(state>>g.shift[0])&g.unshifted;
                const Mask r=(state>>g.shift[1])&g.unshifted;
                if(l>r)state^=((l^r)<<g.shift[0])|((l^r)<<g.shift[1]);
            }else{
                array<Mask,NMAX> pieces;
                for(int i=0;i<g.c;++i)pieces[i]=(state>>g.shift[i])&g.unshifted;
                sort(pieces.begin(),pieces.begin()+g.c);
                state&=~g.affected;
                for(int i=0;i<g.c;++i)state|=pieces[i]<<g.shift[i];
            }
        }
        return state;
    }
    Node solve(Mask state){
        if(!state)return {0,0};
        state=normalize(state);
        if(auto it=memo.find(state);it!=memo.end())return it->second;
        if(++states>cap)throw Cap{};
        // Components of the move-interference graph, not the underlying
        // white-induced tree, are independent. A balanced component d=s
        // is additive relative to the residual via no-minus forest bounds.
        Mask todo=state,rest=0;
        int neutral=0;
        while(todo) {
            Mask q=todo&(~todo+1),part=q;
            while(q) {
                const int u=firstBit(q);
                q&=q-1;
                const Mask added=(conflicts[u]&state)&~part;
                q|=added;part|=added;
            }
            if(part==state)break;
            todo&=~part;
            Node z=(part&(part-1))?solve(part):Node{1,1};
            if(z.d==z.s)neutral+=z.d;
            else rest|=part;
        }
        if(neutral) {
            Node z=solve(rest);
            z.d+=neutral;z.s+=neutral;
            memo.emplace(state,z);return z;
        }
        int low=n+1,high=-1;
        for(int v=0;v<n;++v){
            if(!(hits[v]&state))continue;
            ++vArcs;
            const Node after=solve(state&~hits[v]);
            low=min(low,1+after.s);high=max(high,1+after.d);
        }
        // Published no-minus for partially marked forests applies to actual
        // reached edge sets here, and is a post-condition, not used to solve.
        must(low<=high&&high<=low+1,"forest outcome invariant");
        const Node x{uint8_t(low),uint8_t(high)};
        memo.emplace(state,x);
        return x;
    }
    int degree(int i)const{return int(adj[i].size());}
};

static void one(const string& ln,size_t cap,bool canon){
    auto parts=split(ln,'\t');
    must(parts.size()==4,"expected 4 columns: id/n/ports/edges");
    const int n=integer(parts[1]);
    const auto t=Steady::now();
    Game game(n,parts[3],canon,cap);
    vector<int> ports;
    const string p=parts[2];
    for(int v=0;v<n;++v)if(p=="*"|| (p=="leaves"&&game.degree(v)==1))ports.push_back(v);
    if(p!="*"&&p!="-"&&p!="leaves")for(const auto& s:split(p,',')){
        const int v=integer(s);must(v>=0&&v<n,"port out of range");ports.push_back(v);
    }
    string status="DONE",pList;
    int d=-1,s=-1,pd=-1,ps=-1;
    try{
        const auto x=game.solve(game.complete);
        d=x.d;s=x.s;
        for(int v:ports){
            const auto y=game.solve(game.complete&~game.incident[v]);
            if(y.d>pd|| (y.d==pd&&y.s>ps)){pd=y.d;ps=y.s;pList="";}
            if(y.d==pd&&y.s==ps){
                if(!pList.empty())pList+=',';
                pList+=to_string(v);
            }
        }
    }catch(Cap&){status=d<0?"ROOT_CAP":"PORT_CAP";}
    double elapsed=chrono::duration<double>(Steady::now()-t).count();
    cout<<parts[0]<<'\t'<<n<<'\t'<<d<<'\t'<<s<<'\t'<<pd<<'\t'<<ps<<'\t'
        <<(pList.empty()?"-":pList)<<'\t'<<game.states<<'\t'<<game.vArcs<<'\t'
        <<fixed<<setprecision(6)<<elapsed<<'\t'<<status<<endl;
}

int main(int argc,char** argv){
    try{
        ios::sync_with_stdio(false);cin.tie(nullptr);
        size_t cap=800000;bool canon=true;
        for(int i=1;i<argc;++i){
            if(string(argv[i])=="--no-symmetry")canon=false;
            else if(string(argv[i])=="--cap" && i+1<argc)cap=stoull(argv[++i]);
            else throw runtime_error("expected optional --cap N and --no-symmetry");
        }
        cout<<"id\tn\tD\tS\tbest_marked_D\tbest_marked_S_at_max_D\tbest_ports\tstates\tlegal_actions\tseconds\tstatus\n"<<flush;
        string line;
        while(getline(cin,line))if(!line.empty())one(line,cap,canon);
    }catch(const exception& e){cerr<<e.what()<<'\n';return 1;}
}
