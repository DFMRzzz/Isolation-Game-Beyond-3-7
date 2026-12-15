function lazyFactory(n){
 const all=(1<<n)-1, rep=new Map([[0,0],[all,all]]), O=new Map, P=new Map;
 function canon(m){
  if(rep.has(m))return rep.get(m);
  let c=m,s=m,t=0;
  for(let i=0;i<n;i++)if(m&(1<<i))t|=1<<((n-i)%n);
  const orbit=[];for(let i=0;i<n;i++){
   c=Math.min(c,s,t);orbit.push(s,t);s=((s<<1)&all)|(s>>(n-1));t=((t<<1)&all)|(t>>(n-1));
  }
  for(const z of orbit)rep.set(z,c);return c;
 }
 function moves(r){
  if(O.has(r))return[O.get(r),P.get(r)];
  const o=new Set,p=new Set;
  for(let i=0;i<n;i++){const z=j=>1<<((j+n)%n),a=z(i-2)|z(i-1)|z(i)|z(i+1),b=z(i-1)|z(i);
   if(a&r)o.add(canon(r&~a));if(b&r)p.add(canon(r&~b));
  }
  const [A,B]=[[...o],[...p]];
  O.set(r,A);P.set(r,B);return[A,B];
 }
 return{all,moves,O,rep};
}
function lazyPair(n,m,price,cap){
 const A=lazyFactory(n),B=n===m?A:lazyFactory(m),mem=new Map(), mul=1<<m, can=n===m;let states=0;
 function f(a,b,p){if(!a&&!b)return 0;if(can&&a>b)[a,b]=[b,a];const k=2*(a*mul+b)+p;if(mem.has(k))return mem.get(k);
   if(++states>cap)throw Error("CAP "+states);
   const [ao,ap]=A.moves(a),[bo,bp]=B.moves(b);
   let v=p?f(a,b,0):1000;
   for(const w of ao){const z=5+f(w,b,1-p);v=p?Math.max(v,z):Math.min(v,z);}
   for(const w of bo){const z=5+f(a,w,1-p);v=p?Math.max(v,z):Math.min(v,z);}
   if(p){for(const w of ap)v=Math.max(v,price+f(w,b,0));for(const w of bp)v=Math.max(v,price+f(a,w,0));}
   mem.set(k,v);return v;
 }
 return{n,m,price,d:f(A.all,B.all,0),s:f(A.all,B.all,1),states,local:[A.O.size,B.O.size]};
}
const z=lazyPair(18,18,2,550000);if(z.d!==72||z.s!==72)throw Error(JSON.stringify(z));console.log(JSON.stringify(z));
