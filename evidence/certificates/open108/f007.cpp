// 007/05 | exact threshold on certified archived 108-005-OPEN.
// For any state, F asks whether S can force at least k more moves.
// Unknown is never entered into a proof cache.
#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <set>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
using namespace std;
using u64=uint64_t;
using Wide=__uint128_t;
struct M {
    u64 a=0,b=0,z=0; // left low 64, right low 64, their upper 3 each and seam
    bool operator==(const M&) const = default;
};
M operator&(M x,M y){return {x.a&y.a,x.b&y.b,x.z&y.z};}
M operator|(M x,M y){return {x.a|y.a,x.b|y.b,x.z|y.z};}
M minus_m(M x,M y){return {x.a&~y.a,x.b&~y.b,x.z&~y.z};}
bool any(M x){return x.a|x.b|x.z;}
int cnt(M x){return popcount(x.a)+popcount(x.b)+popcount(x.z);}
bool sub(M x,M y){return !any(minus_m(x,y));}
Wide side(M x,int i){return Wide(i?x.b:x.a)|(Wide((x.z>>(i*3))&7)<<64);}
M pack(Wide l,Wide r,bool e){return {u64(l),u64(r),u64(l>>64)|(u64(r>>64)<<3)|(u64(e)<<6)};}
M bit(int e){
    if(e==134)return {0,0,64};
    return e<67?pack(Wide(1)<<e,0,false):pack(0,Wide(1)<<(e-67),false);
}
template<class F> void bits(M x,F f){
    for(u64 s=x.a;s;s&=s-1)f(countr_zero(s));
    for(u64 s=x.b;s;s&=s-1)f(67+countr_zero(s));
    for(u64 s=x.z&7;s;s&=s-1)f(64+countr_zero(s));
    for(u64 s=(x.z>>3)&7;s;s&=s-1)f(131+countr_zero(s));
    if(x.z&64)f(134);
}
struct MH{
    size_t operator()(M x)const{
        return x.a*0x9e3779b97f4a7c15ULL^rotl(x.b*0xbf58476d1ce4e5b9ULL,24)^x.z*0x94d049bb133111ebULL;
    }
};
struct TK{M r;uint32_t tag;bool operator==(const TK&)const=default;};
struct TH{size_t operator()(const TK& x)const{return MH{}(x.r)^x.tag*0x27d4eb2dULL;}};
string mstr(M x){ostringstream o;o<<hex<<x.z<<":"<<x.b<<":"<<x.a;return o.str();}
struct Bnd{array<int16_t,2> lo{0,0},hi{136,136};};
struct Sc{int lo,hi;bool ex;};
enum A:int8_t{NO=-1,UN=0,YES=1};
const char* astr(A a){return a==YES?"YES":a==NO?"NO":"UNKNOWN";}
const int V=108;
vector<pair<int,int>> edges;
array<M,V> hit{},inc{};
array<M,135> conflict{};
M full,distals, cutright;
bool sym=true, splits=true, useLower=true, useTax=true,dom=true;
uint64_t fc=0, tc=0, fnew=0, tnew=0, splitpass=0, shadowpass=0, limit=0, c_lim=0;
int taxmax=6,firstRoot=-1;
string firstUnknown="";
chrono::steady_clock::time_point until;
unordered_map<M,Bnd,MH> bv;
unordered_map<TK,A,TH> tv;
unordered_map<TK,Sc,TH> sv;
int arm(int x){if((x&8)&&!(x&2))x=(x^8)|2;return x;}
int barm(int x){int a=arm(x&15),b=arm(x>>4&15);if(a>b)swap(a,b);return (x&256)|(b<<4)|a;}
Wide half(Wide x){
    int a=barm(x>>1&511),b=barm(x>>10&511),c=barm(x>>19&511);
    int d=barm(x>>30&511),e=barm(x>>39&511),f=barm(x>>48&511),g=barm(x>>57&511);
    if(b>c)swap(b,c);
    if(e>f)swap(e,f);if(f>g)swap(f,g);if(e>f)swap(e,f);
    return (x&(Wide(1)|(Wide(3)<<28)|(Wide(1)<<66)))|(Wide(a)<<1)|(Wide(b)<<10)|(Wide(c)<<19)|
        (Wide(d)<<30)|(Wide(e)<<39)|(Wide(f)<<48)|(Wide(g)<<57);
}
M norm(M r){
    if(!sym)return r;
    Wide a=half(side(r,0)),b=half(side(r,1));if(a>b)swap(a,b);
    return pack(a,b,r.z&64);
}
void load_graph(const string& path){
    ifstream in(path);
    int n,k;vector<pair<int,int>> original;
    if(!(in>>n>>k)||n!=108||k!=135)throw runtime_error("not the frozen order/size");
    for(int x,y;in>>x>>y;){if(x<0||x>=y||y>=108)throw runtime_error("bad canonical edge");original.emplace_back(x,y);}
    if(original.size()!=135||!is_sorted(original.begin(),original.end())||adjacent_find(original.begin(),original.end())!=original.end())
        throw runtime_error("wrong edge count/order/duplicate");
    for(int off:{0,54}){
        edges.emplace_back(off,off+1);
        for(auto [anchor,nBranch,start]:{array{0,3,2},array{23,4,26}}){
            if(anchor){edges.emplace_back(off+23,off+24);edges.emplace_back(off+24,off+25);}
            for(int i=0;i<nBranch;i++){
                int c=start+7*i+off;
                for(int a:{c+1,c+4}){
                    edges.emplace_back(c,a);edges.emplace_back(a,a+1);
                    distals=distals|bit(edges.size());edges.emplace_back(a+1,a+2);edges.emplace_back(a,a+2);
                }
                edges.emplace_back(anchor+off,c);
            }
        }
        edges.emplace_back(off+2,off+26);
    }
    edges.emplace_back(25,79);
    auto check=edges;sort(check.begin(),check.end());
    if(check!=original)throw runtime_error("edge layout differs from frozen input");
    array<vector<int>,V> adj;
    for(int i=0;i<135;i++){
        auto [a,b]=edges[i];full=full|bit(i);inc[a]=inc[a]|bit(i);inc[b]=inc[b]|bit(i);
        adj[a].push_back(b);adj[b].push_back(a);
    }
    for(int v=0;v<V;v++){hit[v]=inc[v];for(int u:adj[v])hit[v]=hit[v]|inc[u];bits(hit[v],[&](int e){conflict[e]=conflict[e]|hit[v];});}
    cutright=inc[25]|inc[79];
    if(cnt(cutright)!=3)throw runtime_error("unexpected right tip incidence");
    // Verify subgroup generators against the explicit labeled original edge set.
    vector<array<int,V>> perms;
    auto identity=[](){array<int,V> p{};iota(p.begin(),p.end(),0);return p;};
    for(int off:{0,54}){
      for(int c0:{2,9,16,26,33,40,47}){
        int c=off+c0;
        for(int a:{c+1,c+4}){auto p=identity();swap(p[a+1],p[a+2]);perms.push_back(p);}
        auto p=identity();for(int j=1;j<=3;j++)swap(p[c+j],p[c+3+j]);perms.push_back(p);
      }
      for(int c0:{9,33,40}){auto p=identity();for(int j=0;j<=6;j++)swap(p[off+c0+j],p[off+c0+7+j]);perms.push_back(p);}
    }
    {auto p=identity();for(int i=0;i<54;i++)swap(p[i],p[i+54]);perms.push_back(p);}
    u64 rand=19550007;
    for(auto& p:perms){
        array<int,135> em{};
        for(int i=0;i<135;i++){
            auto [x,y]=edges[i];pair<int,int> e=minmax(p[x],p[y]);
            auto it=find(edges.begin(),edges.end(),e);if(it==edges.end())throw runtime_error("invalid claimed automorphism");
            em[i]=int(it-edges.begin());
        }
        for(int j=0;j<24;j++){
            M r{},q{};for(int i=0;i<135;i++){rand^=rand<<13;rand^=rand>>7;rand^=rand<<17;if(rand&8){r=r|bit(i);q=q|bit(em[i]);}}
            if(norm(r)!=norm(q))throw runtime_error("normalize not invariant on generator test");
        }
    }
}
vector<M> parts(M r){
    vector<M> v;
    while(any(r)){
      int j=r.a?countr_zero(r.a):r.b?67+countr_zero(r.b):r.z&7?64+countr_zero(r.z):r.z&56?131+countr_zero(r.z>>3):134;
      M todo=bit(j),c=todo;r=minus_m(r,todo);
      while(any(todo)){
        M q{};bits(todo,[&](int e){q=q|conflict[e];});todo=q&r;r=minus_m(r,todo);c=c|todo;
      }
      v.push_back(c);
    }
    return v;
}
bool over(M r,int t,int k,char mode){
    if(fnew+tnew<limit&&!(c_lim&&fc+tc>=c_lim)&&chrono::steady_clock::now()<until)return false;
    if(firstUnknown.empty())firstUnknown=string(1,mode)+" "+mstr(r)+" "+to_string(t)+" "+to_string(k)+" root_opening="+to_string(firstRoot);
    return true;
}
// Exact thermostat on a small induced ACTION board. Uniform dyadic grid
// is used bottom-up; the frozen root payoff is a dyadic. A signature encodes
// the whole action set, not just an isomorphism heuristic.
struct Mn{int num=-1,j=0;};
unordered_map<M,Mn,MH> tinyByMask;
unordered_map<string,Mn> tinyByActions;
uint64_t tinyWork=0, tinyLimit=1300000; int tinyMax=8;
Mn tiny(M r){
    if(!any(r))return {0,0};
    const int k=cnt(r);if(k>tinyMax)return {};
    if(auto it=tinyByMask.find(r);it!=tinyByMask.end())return it->second;
    array<int,135> rank{};int n=0;bits(r,[&](int e){rank[e]=n++;});
    vector<int> ms;for(M h:hit){
       int b=0;bits(h&r,[&](int e){b|=1<<rank[e];});
       if(b)ms.push_back(b);
    }
    sort(ms.begin(),ms.end());ms.erase(unique(ms.begin(),ms.end()),ms.end());
    string sig(1,char(k));
    for(int x:ms){sig.push_back(char(x&255));sig.push_back(char(x>>8));}
    if(auto it=tinyByActions.find(sig);it!=tinyByActions.end()){
        tinyByMask.emplace(r,it->second);return it->second;
    }
    const int size=1<<k;
    if(tinyWork+uint64_t(k+1)*size>tinyLimit || chrono::steady_clock::now()>=until)return {};
    vector<vector<uint16_t>> next(size);
    for(int Q=1;Q<size;Q++){
      auto& p=next[Q];
      for(int z:ms)if(Q&z)p.push_back(uint16_t(Q&~z));
      sort(p.begin(),p.end());p.erase(unique(p.begin(),p.end()),p.end());
      if(p.empty())throw runtime_error("small live board has no action");
    }
    vector<int> d(size),s(size),u(size),w(size);
    for(int Q=1;Q<size;Q++){
      int l=1<<20,h=-1;for(int z:next[Q]){l=min(l,s[z]);h=max(h,d[z]);}
      d[Q]=1+l;s[Q]=1+h;
    }
    tinyWork+=size;
    int j=0;
    while(d.back()!=s.back()&&j<k){
      ++j;const int a=(2<<j)-1;
      for(int Q=1;Q<size;Q++){
        if(d[Q]==s[Q]){u[Q]=w[Q]=2*d[Q];continue;}
        int l=1<<20,h=-1;for(int z:next[Q]){l=min(l,w[z]);h=max(h,u[z]);}
        u[Q]=a+l;w[Q]=1+h;
        if(u[Q]>w[Q])throw runtime_error("small thermostat crossed between grid steps");
      }
      d.swap(u);s.swap(w);tinyWork+=size;
    }
    if(d.back()!=s.back())throw runtime_error("small thermostat not frozen within edge bound");
    Mn q{d.back(),j};tinyByActions.emplace(sig,q);tinyByMask.emplace(r,q);return q;
}
A frommean(Mn m,int t,int j,int k){
    if(m.num<0)return UN;
    const int64_t a=int64_t(m.num)*(1<<j),b=int64_t(k-t)*(1<<m.j);
    return (t?a>b:a>=b)?YES:NO;
}
struct Move{M rem;int v;};
vector<Move> moves(M r,int t){
    vector<Move> a;
    for(int i=0;i<V;i++)if(any(hit[i]&r))a.push_back({hit[i]&r,i});
    auto key=[&](const Move& a){int c=cnt(a.rem),d=cnt(a.rem&distals);return t==0?pair{c,d}:pair{-d,-c};};
    sort(a.begin(),a.end(),[&](auto& x,auto& y){auto u=key(x),v=key(y);return u==v?x.v<y.v:u>v;});
    vector<Move> ret;
    for(auto a0:a){bool skip=false;
      for(const auto& b:ret)if(a0.rem==b.rem||(dom&&(t==0?sub(a0.rem,b.rem):sub(b.rem,a0.rem)))){skip=true;break;}
      if(!skip)ret.push_back(a0);
    }
    return ret;
}
A F(M r,int t,int k);
A ge(M r,int t,int j,int k);
Sc grid(M r,int j);
A sum_ge(const vector<M>& a,int gridj,int k,bool strict){
    // Tests sum(mean_i) >= k/2^gridj, or > if strict.
    int start=0;
    int maxj=useTax?max(gridj,taxmax):start;
    for(int j=start;j<=maxj;j++){
      long D=0,S=0;bool exact=true,hasOpen=false;
      for(M r:a){Sc x=grid(r,j);D+=x.lo;S+=x.hi;exact&=x.ex;hasOpen|=x.ex&&x.lo<x.hi;}
      const long a0=D*(1L<<gridj), b0=S*(1L<<gridj),q=long(k)*(1L<<j);
      if(!strict){if(a0>=q)return YES;if(b0<q||(b0==q&&hasOpen))return NO;}
      else {if(a0>q||(a0==q&&hasOpen))return YES;if(b0<=q)return NO;}
      if((D==S&&exact)||over({},strict,k,'M'))return UN;
    }
    return UN;
}
A sum_f(const vector<M>& a,int t,int k){return t==0?sum_ge(a,0,k,false):sum_ge(a,0,k-1,true);}
void keep(M r,int t,int k,A z){
    if(z==UN)return;
    auto& b=bv[r];
    if(z==YES){
      b.lo[t]=max<int>(b.lo[t],k);
      if(t==0)b.lo[1]=max<int>(b.lo[1],k);else b.lo[0]=max<int>(b.lo[0],k-1);
    }else{
      b.hi[t]=min<int>(b.hi[t],k);
      if(!t)b.hi[1]=min<int>(b.hi[1],k+1);else b.hi[0]=min<int>(b.hi[0],k);
    }
}
A F(M r,int t,int k){
    ++fc;
    if(k<=0)return YES;
    if(cnt(r)<k)return NO;
    if(k==1)return YES;
    r=norm(r);
    if(auto i=bv.find(r);i!=bv.end()){if(i->second.lo[t]>=k)return YES;if(i->second.hi[t]<=k)return NO;}
    if(A z=frommean(tiny(r),t,0,k);z!=UN){keep(r,t,k,z);return z;}
    if(over(r,t,k,'F'))return UN;
    ++fnew;
    if(splits){
        auto p=parts(r);
        if(p.size()>1){A z=sum_f(p,t,k);if(z!=UN){++splitpass;keep(r,t,k,z);return z;}}
    }
    if(useLower&&(r.a||(r.z&7))&&(r.b||(r.z&56))){
        M u=minus_m(r,cutright);
        if(u!=r&&any(u)){
            // Premarking 25 and 79 makes all cross hits inert. The two portions
            // are disjoint shadows (additional splits within each are allowed).
            vector<M> p;
            if(any(pack(side(u,0),0,false)))p.push_back(pack(side(u,0),0,false));
            if(any(pack(0,side(u,1),false)))p.push_back(pack(0,side(u,1),false));
            if(sum_f(p,t,k)==YES){++shadowpass;keep(r,t,k,YES);return YES;}
        }
    }
    bool u=false;
    for(auto a:moves(r,t)){
        A z=F(minus_m(r,a.rem),1-t,k-1);
        if(z==(t==0?NO:YES)){keep(r,t,k,z);return z;}
        if(z==UN)u=true;
    }
    A z=u?UN:t==0?YES:NO;keep(r,t,k,z);return z;
}
A ge(M r,int t,int j,int k){
    ++tc;
    if(k<=0)return YES;
    if(k>cnt(r)*(1<<j))return NO;
    if(j==0)return F(r,t,k);
    r=norm(r);TK key{r,uint32_t((k<<6)|(j<<1)|t)};
    if(auto i=tv.find(key);i!=tv.end())return i->second;
    if(A z=frommean(tiny(r),t,j,k);z!=UN){tv.emplace(key,z);return z;}
    if(over(r,t,k,'T'))return UN;
    ++tnew;
    auto put=[&](A z){if(z!=UN)tv.emplace(key,z);return z;};
    int c=(k+1)/2;
    if(t==0){
        if(ge(r,0,j-1,c)==YES)return put(YES);
        if(ge(r,0,j-1,k/2)==NO)return put(NO);
        if(ge(r,1,j-1,c)==NO)return put(NO);
    }else{
        if(ge(r,1,j-1,c)==NO)return put(NO);
        if(ge(r,1,j-1,(k+2)/2)==YES)return put(YES);
        if(ge(r,0,j-1,c)==YES)return put(YES);
    }
    // Raw lines apply only if the previous pair of stops strictly brackets
    // the query. Otherwise an earlier frozen state may have a different raw value.
    A l=ge(r,0,j-1,c),h=ge(r,1,j-1,c);
    if(l!=NO||h!=YES)return UN;
    if(splits){
        auto p=parts(r);
        if(p.size()>1){A z=sum_ge(p,j,k-(t==1),t==1);if(z!=UN)return put(z);}
    }
    bool u=false;int q=k-(t==0?(2<<j)-1:1);
    // Edge-mask dominance from ordinary continuation is avoided in tax checks
    // except identical successors; the rounded-mean theorem could also justify it.
    vector<M> used;
    for(int v=0;v<V;v++)if(any(hit[v]&r)){
        const M y=norm(minus_m(r,hit[v]));
        if(find(used.begin(),used.end(),y)!=used.end())continue;
        used.push_back(y);
        A z=ge(y,1-t,j,q);
        if(z==(t==0?NO:YES))return put(z);
        if(z==UN)u=true;
    }
    return put(u?UN:t==0?YES:NO);
}
Sc grid(M r,int j){
    if(!any(r))return {0,0,true};
    r=norm(r);TK key{r,uint32_t(j)};
    if(auto i=sv.find(key);i!=sv.end())return i->second;
    if(Mn m=tiny(r);m.num>=0){
      const int a=m.num*(1<<j),b=1<<m.j;Sc x{a/b,(a+b-1)/b,true};sv.emplace(key,x);return x;
    }
    Sc x{};
    if(j==0){
      bool ex=true;
      auto search=[&](int t){
        int a=1,b=cnt(r),m;
        if(auto i=bv.find(r);i!=bv.end()){a=max<int>(a,i->second.lo[t]);b=min<int>(b,i->second.hi[t]-1);}
        while(a<b){m=(a+b+1)/2;A z=F(r,t,m);if(z==UN){ex=false;break;}if(z==YES)a=m;else b=m-1;}
        return pair{a,b};
      };
      auto d=search(0);
      if(d.first==d.second){
        A z=F(r,1,d.first+1);
        if(z!=UN)x={d.first,d.first+int(z==YES),true};else x={d.first,d.first+1,false};
      }else x={d.first,min(cnt(r),d.second+1),false};
    }else {
      Sc p=grid(r,j-1);
      if(!p.ex||p.lo==p.hi)x={2*p.lo,2*p.hi,p.ex};
      else {
        A d=ge(r,0,j,2*p.lo+1),s=ge(r,1,j,2*p.hi);
        x={2*p.lo+int(d==YES),2*p.hi-int(s==NO),d!=UN&&s!=UN};
      }
    }
    if(x.ex)sv.emplace(key,x);
    return x;
}
int main(int argc,char**argv){
 try {
    if(argc<7)throw runtime_error("usage: one108 EDGE ROOT|V S|D k budget seconds [marks separated by commas or '-']; V is 0...107");
    load_graph(argv[1]);
    const string mode=argv[2],role=argv[3];if(role!="D"&&role!="S")throw runtime_error("bad role");
    int t=role=="S",k=stoi(argv[4]);limit=stoull(argv[5]);int seconds=stoi(argv[6]);
    if(limit<1||limit>400000||seconds<1||seconds>45)throw runtime_error("bounded execution only");
    until=chrono::steady_clock::now()+chrono::seconds(seconds);
    if(const char* p=getenv("F007_TAXMAX"))taxmax=stoi(p);
    if(const char* p=getenv("F007_TINY"))tinyMax=stoi(p);
    if(tinyMax<0||tinyMax>10)throw runtime_error("tinyMax outside 0..10");
    if(taxmax<0||taxmax>9)throw runtime_error("taxmax outside 0..9");
    sym=!getenv("F007_NOSYM");splits=!getenv("F007_NOSPLIT");useLower=!getenv("F007_NOLOWER");useTax=!getenv("F007_NOTAX");dom=!getenv("F007_NODOM");
    M r=full;
    if(argc>=8&&string(argv[7])!="-"){stringstream st(argv[7]);string s;while(getline(st,s,',')){int x=stoi(s);if(x<0||x>=V)throw runtime_error("bad mark");r=minus_m(r,inc[x]);}}
    cout<<"F007 root_turn="<<role<<" target="<<k<<" root_active_edges="<<cnt(r)<<" limit="<<limit<<" taxmax="<<taxmax<<"\n";
    if(mode=="F"){ A z=F(r,t,k);cout<<"DIRECT "<<astr(z)<<"\n"; }
    else if(mode.rfind("TAX",0)==0){ int j=stoi(mode.substr(3)); if(j<0||j>9)throw runtime_error("bad tax grid level"); Sc z=grid(r,j);cout<<"TAX exact="<<z.ex<<" lo="<<z.lo<<" hi="<<z.hi<<"\n"; }
    else if(mode=="ROOT" && (k<=0||!any(r))){cout<<"ROOT "<<(k<=0?"YES":"NO")<<" terminal=1\n";}
    else if(mode=="ROOT"){
      // Preserve all labeled first-walk outcomes, even if one decides the root.
      vector<int> order={2,9,16,25,24,23,26,54+2,54+9,54+16,54+25,54+24,54+23,54+26};
      for(int i=0;i<V;i++)if(find(order.begin(),order.end(),i)==order.end())order.push_back(i);
      unordered_map<M,pair<int,A>,MH> rows;int no=0,yes=0,unknown=0;
      for(int v:order)if(any(hit[v]&r)){
        M q=minus_m(r,hit[v]),c=norm(q);auto i=rows.find(c);A z;int rep=v;
        if(i!=rows.end()){z=i->second.second;rep=i->second.first;}
        else {firstRoot=v;z=F(q,t^1,k-1);rows.emplace(c,pair{v,z});}
        cout<<"opening "<<v<<" rep="<<rep<<" child="<<astr(z)<<" elapsed_f="<<fnew<<" elapsed_t="<<tnew<<" active="<<cnt(q)<<" rkey="<<mstr(c)<<"\n"<<flush;
        no+=z==NO;yes+=z==YES;unknown+=z==UN;
      }
      A z=t==0?(no?NO:unknown?UN:YES):(yes?YES:unknown?UN:NO);
      cout<<"ROOT "<<astr(z)<<" child_yes="<<yes<<" child_no="<<no<<" child_unknown="<<unknown<<" representatives="<<rows.size()<<"\n";
    }else{
      int v=stoi(mode);if(v<0||v>=V||!any(hit[v]&r))throw runtime_error("illegal requested first move");
      M q=minus_m(r,hit[v]);firstRoot=v;A z=F(q,t^1,k-1);
      cout<<"opening "<<v<<" child="<<astr(z)<<" active="<<cnt(q)<<" rkey="<<mstr(norm(q))<<"\n";
    }
    cout<<"f="<<fnew<<" tax="<<tnew<<" callsF="<<fc<<" callsTax="<<tc<<" cacheF="<<bv.size()<<" cacheTax="<<tv.size()<<" cacheStops="<<sv.size()<<" split="<<splitpass<<" shadow="<<shadowpass<<" tiny_boards="<<tinyByActions.size()<<" tiny_grid_states="<<tinyWork<<"\n";
    if(!firstUnknown.empty())cout<<"first_limit_state "<<firstUnknown<<"\n";
 }catch(const exception& e){cout<<"ERROR "<<e.what()<<"\n";return 2;}
}

