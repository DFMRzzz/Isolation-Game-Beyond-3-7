// Targeted certificate search: can S force at least k moves?
// The solver is outcome-equivalent (not necessarily search-equivalent) to
// full minimax. Proven component additivity, monotonic interval memoization.
#define main unused_exact_entrypoint
#include "peeled.cpp"
#undef main

static int bits(Mask x){return popcount(UInt(x))+popcount(UInt(x>>64));}
struct Ivl {
    array<int,2> low{0,0},high{0,0}; // D=0, S=1
    void transfer(){
        low[1]=max(low[1],low[0]);low[0]=max(low[0],low[1]-1);
        high[0]=min(high[0],high[1]);high[1]=min(high[1],high[0]+1);
        must(low[0]<=high[0]&&low[1]<=high[1],"contradictory bounds");
    }
};
struct BoundGame{
    Game game;
    unordered_map<Mask,Ivl,H> values;
    vector<int> sortedEdges;
    size_t cap;
    uint64_t queries=0,peeled=0,dead=0;
    int depth_limit=10;
    explicit BoundGame(int n,const string& es,size_t maxStates)
        :game(n,es,true,maxStates),cap(maxStates){
        sortedEdges.resize(n-1);
        iota(sortedEdges.begin(),sortedEdges.end(),0);
        sort(sortedEdges.begin(),sortedEdges.end(),[&](int a,int b){
            return bits(game.conflicts[a])<bits(game.conflicts[b]);
        });
        values.reserve(4096);
    }
    pair<Mask,int> strip(Mask r){
        Mask remaining=r,core=0;
        int add=0;
        while(remaining){
            Mask q=remaining&(~remaining+1),part=q;
            while(q){
                const int i=firstBit(q);q&=q-1;
                const Mask later=(game.conflicts[i]&r)&~part;
                part|=later;q|=later;
            }
            if(part==r)return {r,0};
            if(bits(part)<=depth_limit){
                auto z=game.solve(part);
                if(z.d==z.s){++peeled;add+=z.d;}
                else core|=part;
            }else core|=part;
            remaining&=~part;
        }
        return {core,add};
    }
    Ivl initialize(Mask r){
        const int count=bits(r);
        int packing=0;Mask rem=r;
        for(int i:sortedEdges){
            if(rem&bit(i)){
                ++packing;rem&=~game.conflicts[i];if(!rem)break;
            }
        }
        rem=r;int cover=0;
        while(rem && 2*cover<count){
            Mask best=0;int score=-1;
            for(int v=0;v<game.n;++v){
                const Mask removed=rem&game.hits[v];
                int num=bits(removed);
                if(num>score){best=removed;score=num;}
            }
            ++cover;rem&=~best;
        }
        const int x=rem?count:min(count,2*cover-1);
        const int y=rem?count:min(count,2*cover);
        return {{packing,packing},{x,y}};
    }
    bool go(Mask r,int side,int th){
        ++queries;
        if(th<=0)return true;
        if(!r)return false;
        r=game.normalize(r);
        if(bits(r)<=depth_limit){Node z=game.solve(r);return (side?z.s:z.d)>=th;}
        auto lookup=values.find(r);
        if(lookup==values.end()){
            auto [q,cost]=strip(r);
            if(cost)return go(q,side,th-cost);
            if(values.size()>=cap)throw Cap{};
            lookup=values.emplace(r,initialize(r)).first;
        }
        auto& b=lookup->second;
        int lo=b.low[side],hi=b.high[side];
        if(lo>=th||hi<th){++dead;return lo>=th;}
        vector<pair<int,Mask>> moves;
        for(int u=0;u<game.n;++u){
            Mask removed=r&game.hits[u];
            if(removed)moves.emplace_back((side?1:-1)*bits(removed),game.normalize(r&~removed));
        }
        sort(moves.begin(),moves.end());
        moves.erase(unique(moves.begin(),moves.end()),moves.end());
        bool outcome=!side;
        for(auto [pref,after]:moves){
            (void)pref;
            bool next=go(after,1-side,th-1);
            if(next==bool(side)){outcome=next;break;}
        }
        if(outcome)b.low[side]=max(b.low[side],th);
        else b.high[side]=min(b.high[side],th-1);
        b.transfer();
        return outcome;
    }
};

int main(int argc,char** argv){
    try{
        ios::sync_with_stdio(false);cin.tie(nullptr);
        size_t cap=1200000;
        if(argc==3 && string(argv[1])=="--cap")cap=stoull(argv[2]);
        else if(argc!=1)throw runtime_error("usage: optional --cap N");
        cout<<"id\tn\tmarker\tside\tk\tat_least\tinterval_states\tlocal_exact_states\tqueries\tpeeled\tshortcut\ts\n"<<flush;
        for(string line;getline(cin,line);) {
            if(line.empty())continue;
            const auto f=split(line,'\t');
            must(f.size()==6,"format: id n marker D-or-S K edges");
            int n=integer(f[1]),side=f[3]=="S",k=integer(f[4]);
            must(f[3]=="D"||f[3]=="S","unknown side");
            const auto start=Steady::now();
            BoundGame g(n,f[5],cap);
            Mask r=g.game.complete;
            if(f[2]!="-"){
                for(const auto& a:split(f[2],',')){
                    int w=integer(a);must(0<=w&&w<n,"bad port");
                    r&=~g.game.incident[w];
                }
            }
            string answer;
            try{answer=g.go(r,side,k)?"YES":"NO";}
            catch(Cap&){answer="CAP";}
            cout<<f[0]<<'\t'<<n<<'\t'<<f[2]<<'\t'<<f[3]<<'\t'<<k<<'\t'<<answer<<'\t'
                <<g.values.size()<<'\t'<<g.game.states<<'\t'<<g.queries<<'\t'
                <<g.peeled<<'\t'<<g.dead<<'\t'<<fixed<<setprecision(6)
                <<chrono::duration<double>(Steady::now()-start).count()<<endl;
        }
    }catch(const exception& e){cerr<<e.what()<<'\n';return 1;}
}
