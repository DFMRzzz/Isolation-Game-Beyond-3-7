// Targeted D2/D9 continuation on original UNMARKED 135-edge board.
#define main other_main
#include "f007.cpp"
#undef main
int main(int argc,char**argv){
 try{
   if(argc<5||argc>7)throw runtime_error("usage: leafcheck007 EDGE D_opening total_states seconds [one S reply [one D response]]");
   int v=stoi(argv[2]);if(v!=2&&v!=9)throw runtime_error("scope D2/D9 only");
   limit=stoull(argv[3]);int sec=stoi(argv[4]);
   if(limit<1||limit>400000||sec<1||sec>30)throw runtime_error("outside token");
   until=chrono::steady_clock::now()+chrono::seconds(sec);
   useLower=!getenv("F007_NOLOWER");
   load_graph(argv[1]);
   M r=minus_m(full,hit[v]),e=inc[55];
   if(cnt(e)!=1||!any(e&r)||any(inc[1]&r))throw runtime_error("exactly other extra left edge must remain");
   firstRoot=v;
   if(argc==7&&string(argv[5])=="X"){
     int w=stoi(argv[6]);if(w<0||w>=V)throw runtime_error("bad fixed D response");
     for(int u;cin>>u;){
       if(u<0||u>=V||!any(hit[u]&r))throw runtime_error("bad input S reply to fixed response test");
       M q=minus_m(r,hit[u]);
       if(!any(hit[w]&q)){cout<<"D"<<v<<" S"<<u<<" D"<<w<<" ILLEGAL\n";continue;}
       q=minus_m(q,hit[w]);A z=F(q,1,44);
       cout<<"D"<<v<<" S"<<u<<" D"<<w<<" F(S,44)="<<astr(z)<<" rkey="<<mstr(norm(q))<<" cumF="<<fnew<<" cumTax="<<tnew<<"\n"<<flush;
     }
     if(!firstUnknown.empty())cout<<"first_limit_state "<<firstUnknown<<"\n";
     return 0;
   }
   if(argc>=6){
     int u=stoi(argv[5]);if(u<0||u>=V||!any(r&hit[u]))throw runtime_error("illegal focused S reply");
     M q=minus_m(r,hit[u]);int w=-1;
     if(argc==7){w=stoi(argv[6]);if(w<0||w>=V||!any(q&hit[w]))throw runtime_error("illegal focused D response");q=minus_m(q,hit[w]);}
     A z=F(q,w<0?0:1,w<0?45:44);
     if(w>=0){cout<<"D"<<v<<" S"<<u<<" D"<<w<<" DIRECT F(S,44)="<<astr(z)<<" rkey="<<mstr(norm(q))<<" expandedF="<<fnew<<" expandedTax="<<tnew<<" split="<<splitpass<<" tiny_boards="<<tinyByActions.size()<<"\n";if(!firstUnknown.empty())cout<<"first_limit_state "<<firstUnknown<<"\n";return 0;}
     cout<<"D"<<v<<" S"<<u<<" DIRECT F(D,45)="<<astr(z)<<" rkey="<<mstr(norm(q))
         <<" expandedF="<<fnew<<" expandedTax="<<tnew<<" split="<<splitpass<<" shadow="<<shadowpass
         <<" tiny_boards="<<tinyByActions.size()<<" tiny_grid_states="<<tinyWork<<"\n";
     if(!firstUnknown.empty())cout<<"first_limit_state "<<firstUnknown<<"\n";
     return 0;
   }
   vector<int> order{25,79,24,78,23,77};
   auto priority=moves(r,1);
   for(auto q:priority)if(find(order.begin(),order.end(),q.v)==order.end())order.push_back(q.v);
   for(int u=0;u<V;u++)if(find(order.begin(),order.end(),u)==order.end())order.push_back(u);
   unordered_map<M,tuple<int,A,string>,MH> seen;
   bool anyYes=false, anyUnknown=false;int rows=0;size_t leafproof=0,ordinaryproof=0;
   for(int u:order){
      M h=hit[u]&r;
      if(!any(h))continue;
      ++rows;M q=minus_m(r,h),key=norm(q);int rep=u;A z=UN;string why="-";
      if(auto it=seen.find(key);it!=seen.end())tie(rep,z,why)=it->second;
      else{
        if(any(e&q)){
          M smaller=minus_m(q,e);
          const A one=F(smaller,0,44);
          if(one==NO){z=NO;why="oldD_at_most43_plus_one_edge";++leafproof;}
          if(one==YES&&F(smaller,0,45)==YES){z=YES;why="monotone_shadow45";++leafproof;}
        }
        if(z==UN){
          z=F(q,0,45);
          if(z!=UN){why="ordinaryF45";++ordinaryproof;}
        }
        seen.emplace(key,tuple{rep,z,why});
      }
      anyYes|=z==YES;anyUnknown|=z==UN;
      cout<<"D"<<v<<" S"<<u<<" representative="<<rep<<" F(D,45)="<<astr(z)<<" why="<<why
          <<" old_leaf_alive="<<any(e&q)<<" rkey="<<mstr(key)<<" cum_f="<<fnew<<" cum_tax="<<tnew<<"\n"<<flush;
      if(anyYes)break; // A single true S reply settles this opening.
   }
   cout<<"D"<<v<<"_child_S46="<<astr(anyYes?YES:anyUnknown?UN:NO)<<" legal_rows_visited="<<rows<<" representatives="<<seen.size()<<"\n";
   cout<<"expandedF="<<fnew<<" expandedTax="<<tnew<<" leaf_proofs="<<leafproof<<" direct_proofs="<<ordinaryproof
       <<" tiny_boards="<<tinyByActions.size()<<" tiny_grid_states="<<tinyWork<<"\n";
   if(!firstUnknown.empty())cout<<"first_limit_state "<<firstUnknown<<"\n";
 }catch(const exception& e){cout<<"ERROR "<<e.what()<<"\n";return 2;}
}

