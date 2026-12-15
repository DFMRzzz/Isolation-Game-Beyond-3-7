// Independent W61 certificate via two exact raw residual-edge components and one explicit junction.
// g++ -O3 -std=c++20 -I../../Q1955-004A/02 junction.cpp
#define main old_raw_cli
#include "sym_plus.cpp"
#undef main
struct HitLimit{};
struct Vertex {U a,b;bool via;int score;};
struct Pair{
 Game g;
 U effect=0;
 size_t calls=0, cap;
 bool pessimistic,allowS;
 unordered_map<U,unsigned> memo[2][2];
 Pair(const vector<pair<int,int>>&e,int port,size_t lim,bool pessim,bool allow):
   g(30,e,port,lim,true,true),cap(lim),pessimistic(pessim),allowS(allow){
   for(int i=0;i<(int)e.size();i++)if(e[i].first==port||e[i].second==port)effect|=U(1)<<i;
 }
 struct Strength {int dlo,shi,gap;};
 Strength ranks(U a,U b){
  int da=g.solve(a,0),sa=g.solve(a,1),db=g.solve(b,0),sb=g.solve(b,1);
  return {da+db,sa+sb,max(sa-da,sb-db)};
 }
 U key(U a,U b){
  a=g.norm(g.root,a);b=g.norm(g.root,b);
  if(a>b)swap(a,b);
  return (a<<29)|b;
 }
 vector<U> opts(U a,int t){
  vector<U> q,r;for(U m:g.masks)if(m&a)q.push_back(m&a);
  sort(q.begin(),q.end(),[&](U x,U y){int c=popcount(x)-popcount(y);return c?(t?c<0:c>0):x<y;});
  q.erase(unique(q.begin(),q.end()),q.end());
  for(U x:q){
   bool drop=false;
   for(U y:r)if(t?(x&y)==y:(x&y)==x){drop=true;break;}
   if(!drop)r.push_back(x);
  }
  return r;
 }
 bool ge(U a,U b,int t,bool via,int k){
  if(k<=0)return true;
  if(k>popcount(a)+popcount(b))return false;
  if(k==1)return (a||b);
  if(!((a|b)&effect))via=false;
  U h=key(a,b);
  auto &table=memo[t][via];
  if(auto it=table.find(h);it!=table.end()){
   auto v=it->second;
   if(k<=int(v&255))return true;
   if((v>>8)&&k>=int(v>>8))return false;
  }
  // Monotonicity bound or exact pruning from ordinary disjoint-forest partial d,s order.
  auto p=ranks(a&~(via?effect:0),b&~(via?effect:0));
  if(k<=p.dlo+(t?p.gap:0))return true;
  if(!via&&k>p.shi-(t?0:p.gap))return false;
  if(++calls>cap)throw HitLimit{};
  vector<Vertex> c;
  if(via&&(!t||allowS))c.push_back({a&~effect,b&~effect,false,999});
  for(U z:opts(a,t))c.push_back({a^z,b,via,0});
  if(g.norm(g.root,a)!=g.norm(g.root,b))for(U z:opts(b,t))c.push_back({a,b^z,via,0});
  for(auto &x:c)if(x.score!=999){
   x.score=ranks(x.a,x.b).dlo;
   if(via){
    const auto y=ranks(x.a&~effect,x.b&~effect);
    x.score=2*x.score+y.dlo+y.gap;
   }
  }
  sort(c.begin(),c.end(),[&](const Vertex&x,const Vertex&y){
   if((x.score==999)!=(y.score==999))return x.score==999;
   return t?x.score>y.score:x.score<y.score;
  });
  bool ans=!t;
  for(auto &x:c){
   bool z;
   if(via&&!x.via&&pessimistic)z=k-1<=p.dlo+(!t?p.gap:0);
   else z=ge(x.a,x.b,t^1,x.via,k-1);
   if(z==bool(t)){ans=t;break;}
  }
  auto &v=table[h];
  if(ans) v=(v&~255u)|max(int(v&255),k);
  else {int old=v>>8;v=(v&255u)|(unsigned(old?min(old,k):k)<<8);}
  return ans;
 }
};
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);
 const int lim=argc>1?stoi(argv[1]):2000000;
 const bool pessim=argc>2&&stoi(argv[2]);
 const bool crosses=argc<4||stoi(argv[3]);
 int n,t,k,p,q;
 while(cin>>n>>t>>k>>p>>q){
  vector<pair<int,int>> e(60);for(auto &[u,v]:e)if(!(cin>>u>>v))return 2;
  if(n!=61||p!=60||q!=-1||e[58].second!=60||e[59].second!=60||
    e[58].first+30!=e[59].first)return 3;
  for(int i=0;i<29;i++)if(e[i].first+30!=e[i+29].first||e[i].second+30!=e[i+29].second)return 4;
  const int port=e[58].first; e.resize(29);
  Pair game(e,port,lim,pessim,crosses);
  try {bool z=game.ge((U(1)<<29)-1,(U(1)<<29)-1,t,true,k);cout<<z;}
  catch(HitLimit const&){cout<<"NA";}
  catch(Limit const&){cout<<"NA_local";}
  cout<<" "<<game.calls<<" "<<game.g.memo[0].size()+game.g.memo[1].size()<<endl;
 }
}
