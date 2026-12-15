// A single Z30. Copy into a .js file and run with Node.
function check(weak) {
const ports=[2,5,9,12,17,20,24,27],edges=[[0,15]],I=Array(30).fill(0),A=Array(30).fill(0);
for(const r of [0,15])for(const c of [r+1,r+8]){
 edges.push([r,c]);
 for(const a of [c+1,c+4])edges.push([c,a],[a,a+1],[a+1,a+2]);
}
edges.forEach(([a,b],j)=>{I[a]|=1<<j; I[b]|=1<<j});
const hit=I.slice();
for(const [a,b] of edges){hit[a]|=I[b]; hit[b]|=I[a]}
for(let i=0;i<ports.length;i++){
 for(let j=0;j<3;j++)A[ports[i]+j]=1<<i;
}

// Maps for R and V respectively.
const M=[new Map(),new Map()];
function key(E,F,G,T){
 let C=[];
 for(let j=0;j<4;j++){
  let e=(E>>>(1+7*j))&127, f=(F>>>(2*j))&3, g=(G>>>(2*j))&3;
  let a=((e>>>1)&7)+8*(f&1), b=((e>>>4)&7)+8*(f>>>1);
  if((a>=8&&a<12)||(b>=8&&b<12))throw Error("missing e3");
  if(a>=8)a+=T&&j===0?16:(g&1)?8:0;
  if(b>=8)b+=(g&2)?8:0;
  C[j]=(e&1)+2*Math.min(a,b)+64*Math.max(a,b);
 }
 let x=Math.min(C[0],C[1])+2048*Math.max(C[0],C[1]);
 let y=Math.min(C[2],C[3])+2048*Math.max(C[2],C[3]);
 return (E&1)+2*(Math.min(x,y)+4194304*Math.max(x,y));
}
function R(e,f,g,t){return q(e,f,g,t,0)}
function V(e,f,g,t){return q(e,f,g,t,1)}
function q(E,F,G,T,w){
 if(T>1)throw Error('T must be the first arm');
 if(!E){if(F)throw Error("empty flag");return w?0:Infinity}
 if((G&~F)||(T&~F)||(T&G))throw Error("flag type");
 const k=key(E,F,G,T),m=M[w];
 if(m.has(k))return m.get(k);
 let z=w?0:Infinity;
 if(w&&!G&&!T){let d=R(E,F,G,T);z=d+2+(d&1)}
 for(let i=0;i<8;i++)if(F&(1<<i)){
  const a=1<<i, f=F^a,g=G&~a,t=T&~a,p=ports[i],b=G&a?1:0,u=T&a?1:0;
  let r=V(b?E&~I[p]:E,f,g,t);
  if(w){
   z=Math.max(z,r,2+u+V(E&~hit[p],f,g,t),(2-b-(weak?0:u))+V(E&~hit[p+1],f,g,t));
   if(!b)z=Math.max(z,1+(weak?u:0)+V(E&~hit[p+2],f,g,t));
  }else z=Math.min(z,r-2-b-(weak?0:u));
 }
 for(let v=0;v<38;v++){
  const real=v<30, i=real?0:v-30, mask=real?hit[v]:I[ports[i]], bit=real?A[v]:1<<i;
  if(!(E&mask)||(!real&&(!w||(G&bit))))continue;
  let a=F&bit;
  if(real&&a&&!ports.includes(v))continue;
  let f=F&~a,g=G&~a,t=T&~a,e=E&~mask,b=(a&G)?1:0;
  if(w)z=Math.max(z,Math.min(1+V(e,f,g,t),4+R(e,f,g,t))-b);
  else z=Math.min(z,V(e,f,g,t)-b);
 }
 if(!Number.isFinite(z))throw Error("no D");
 m.set(k,z);return z;
}
const full=(1<<edges.length)-1;

const seen=new Set();
for(let t=weak?1:0;t<=1;t++){
 let stats=Array(9).fill(0),cases=0;
 for(let g=0;g<256;g++)if(!(g&t)){
  const j=g.toString(2).replaceAll('0','').length;
  if(weak&&(j&1))continue;
  const k=key(full,255,g,t);
  if(seen.has(k))continue;
  seen.add(k);
  const v=V(full,255,g,t);
  if(v>26-Math.ceil(j/2))throw Error(JSON.stringify([weak,g,t,v]));
  stats[j]=Math.max(stats[j],v);cases++;
 }
 if(cases!==(weak?18:t?36:21))throw Error("unexpected orbit count");
 console.log({weak,t,cases,stats,states:M.map(m=>m.size)});
}
}
check(false);
check(true);
