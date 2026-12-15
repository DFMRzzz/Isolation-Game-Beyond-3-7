// Exact residual-edge game; quotient by a subgroup of tree automorphisms preserving root.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;
using U=uint64_t;
struct Limit{};
struct Item{
 string shape="()";
 int num=0;
 vector<pair<int,int>> children; // vertex, original incident edge
 vector<pair<int,int>> groups; // intervals in children, contiguous identical types
};
struct Game{
 vector<vector<pair<int,int>>> adj;
 vector<U> masks;
 vector<Item> tr;
 unordered_map<U,int> memo[2];
 size_t cap;
 bool use_sym, use_dom;
 int root;
 Game(int n,const vector<pair<int,int>>& e,int r,size_t cap,bool sym,bool dom):
 adj(n),masks(n),tr(n),cap(cap),use_sym(sym),use_dom(dom),root(r){
   for(int i=0;i<int(e.size());++i){
     auto [a,b]=e[i]; adj[a].push_back({b,i});adj[b].push_back({a,i});
   }
   for(int a=0;a<n;++a){
     U N=U(1)<<a;
     for(auto [b,j]:adj[a])N|=U(1)<<b;
     for(int j=0;j<int(e.size());++j){
       auto [x,y]=e[j]; if(N&((U(1)<<x)|(U(1)<<y)))masks[a]|=U(1)<<j;
     }
   }
   sort(masks.begin(),masks.end());masks.erase(unique(masks.begin(),masks.end()),masks.end());
   if(sym)init(root,-1);
 }
 void init(int v,int parent){
   auto &out=tr[v];
   for(auto [u,i]:adj[v])if(u!=parent){init(u,v);out.children.push_back({u,i});}
   sort(out.children.begin(),out.children.end(),[&](auto a,auto b){return tr[a.first].shape<tr[b.first].shape;});
   out.shape="(";
   for(auto [u,i]:out.children){out.num+=1+tr[u].num;out.shape+=tr[u].shape;}
   out.shape+=')';
   for(int i=0;i<int(out.children.size());){
     int j=i+1;while(j<int(out.children.size())&&tr[out.children[i].first].shape==tr[out.children[j].first].shape)++j;
     out.groups.push_back({i,j});i=j;
   }
 }
 U norm(int v,U R) const{
   const auto &x=tr[v]; U ret=0;int bits=0;
   for(auto [i,j]:x.groups){
     U current[64];
     for(int p=i;p<j;++p){auto [u,k]=x.children[p];current[p-i]=(norm(u,R)<<1)|((R>>k)&1);}
     if(j-i>1)sort(current,current+(j-i));
     int step=1+tr[x.children[i].first].num;
     for(int p=i;p<j;++p){ret|=current[p-i]<<bits;bits+=step;}
   }
   return ret;
 }
 int solve(U r,int t){
   if(!r)return 0;
   U key=use_sym?norm(root,r):r;
   auto &mem=memo[t];auto it=mem.find(key);
   if(it!=mem.end())return it->second;
   if(memo[0].size()+memo[1].size()>=cap)throw Limit{};
   U q[64];int n=0;
   for(U m:masks){U x=m&r;if(x)q[n++]=x;}
   sort(q,q+n,[t](U a,U b){if(popcount(a)!=popcount(b))return t?popcount(a)<popcount(b):popcount(a)>popcount(b);return a<b;});
   n=unique(q,q+n)-q;
   int best=t?0:popcount(r);
   for(int i=0;i<n;++i){
     if(use_dom){
       bool bad=false;
       for(int j=0;j<i&&!bad;++j)bad=t?(q[i]&q[j])==q[j]:(q[i]&q[j])==q[i];
       if(bad)continue;
     }
     int k=1+solve(r^q[i],t^1);best=t?max(best,k):min(best,k);
     if(best==(t?popcount(r):1))break;
   }
   mem.emplace(key,best);return best;
 }
};
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);
 size_t cap=argc>1?stoull(argv[1]):500000;
 bool sym=argc<=2||stoi(argv[2]);bool dom=argc<=3||stoi(argv[3]);
 for(int n,r,t,p;cin>>n>>r>>t>>p;){
   if(n<2||n>64||r<0||r>=n||t<0||t>1)throw invalid_argument("n r t");
   vector<pair<int,int>> e(n-1);vector<int> par(n);
   for(int i=0;i<n;++i)par[i]=i;
   auto rt=[&](int v){while(par[v]!=v)v=par[v];return v;};
   for(auto &[a,b]:e){
     if(!(cin>>a>>b)||a<0||a>=b||b>=n||rt(a)==rt(b))throw invalid_argument("edge");
     par[rt(a)]=rt(b);
   }
   if(!is_sorted(e.begin(),e.end()))throw invalid_argument("order");
   U live=(U(1)<<(n-1))-1;
   if(p>=0) for(int j=0;j<n-1;++j) if(e[j].first==p||e[j].second==p)live&=~(U(1)<<j);
   Game g(n,e,r,cap,sym,dom);
   try {int v=g.solve(live,t);cout<<v<<' '<<g.memo[0].size()+g.memo[1].size()<<endl;}
   catch(const Limit&){cout<<"NA "<<g.memo[0].size()+g.memo[1].size()<<endl;}
 }
}
