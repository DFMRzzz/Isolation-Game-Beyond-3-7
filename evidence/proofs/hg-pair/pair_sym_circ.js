
function circular(n) {
 const all=(1<<n)-1, rep=new Int16Array(1<<n), u=[],seen=new Map;
 function flip(m){let v=0;for(let i=0;i<n;i++)if(m&(1<<i))v|=1<<((n-i)%n);return v;}
 function spin(m){return ((m<<1)&all)|(m>>(n-1));}
 for (let m=0;m<=all;m++) {
   let s=m,t=flip(m),c=m;
   for(let i=0;i<n;i++){c=Math.min(c,s,t);s=spin(s);t=spin(t);}
   if(!seen.has(c)){seen.set(c,u.length);u.push(c);}rep[m]=seen.get(c);
 }
 const O=[],P=[];
 for(let r of u){const o=new Set,p=new Set;
  for(let i=0;i<n;i++){const z=j=>1<<((j+n)%n),a=z(i-2)|z(i-1)|z(i)|z(i+1),b=z(i-1)|z(i);
   if(a&r)o.add(rep[r&~a]);if(b&r)p.add(rep[r&~b]);}
  O.push([...o]);P.push([...p]);
 }
 return{O,P,start:rep[all],size:u.length};
}
function pair(n,m,price,allow){
 const A=circular(n),B=n===m?A:circular(m),mem=new Int16Array(2*A.size*B.size).fill(-1);
 let states=0;
 function f(a,b,p){
  if(!(a||b))return 0;
  if(n===m&&a>b)[a,b]=[b,a];
  const key=2*(a*B.size+b)+p;
  if(mem[key]>=0)return mem[key];
  states++;
  let v=p?(allow?f(a,b,0):0):10000;
  for(let w of A.O[a]){const z=5+f(w,b,1-p);v=p?Math.max(v,z):Math.min(v,z);}
  for(let w of B.O[b]){const z=5+f(a,w,1-p);v=p?Math.max(v,z):Math.min(v,z);}
  if(p){
   for(let w of A.P[a])v=Math.max(v,price+f(w,b,0));
   for(let w of B.P[b])v=Math.max(v,price+f(a,w,0));
  }
  mem[key]=v;return v;
 }
 return {n,m,price,allow,d:f(A.start,B.start,0),s:f(A.start,B.start,1),states,local:[A.size,B.size]};
}
for(const ns of [[8,8],[8,13],[13,13]])for(const price of [1,2]){const r=pair(...ns,price,true);if(r.d!==2*(ns[0]+ns[1])+price-2||r.s!==r.d)throw Error(JSON.stringify(r));console.log(JSON.stringify(r));}
