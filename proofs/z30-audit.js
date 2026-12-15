// Independent original-closed-neighbourhood implementation; case 1.
{
function auditEight(){
 const es=[[0,15]],ps=[2,5,9,12,17,20,24,27],fl=Array(38).fill(0),special=Array(38).fill(0);
 for(const r of [0,15])for(const x of [r+1,r+8]){
    es.push([r,x]);for(const t of [x+1,x+4])es.push([x,t],[t,t+1],[t+1,t+2])
 }
 const near=Array.from({length:30},(_,i)=>new Set([i]));
 for(const [a,b] of es){near[a].add(b);near[b].add(a)}
 for(let k=0;k<8;k++){
   let p=ps[k];near.push(new Set([p]));fl[p]=fl[p+1]=fl[p+2]=fl[30+k]=special[p+1]=special[p+2]=1<<k;
 }
 const hits=near.map(T=>es.reduce((M,[a,b],i)=>T.has(a)||T.has(b)?M|1<<i:M,0));
const mem=[new Map(),new Map()], R=0,V=1, M=999;let minR=1e5,minV=1e5,maxR=-1e5,maxV=-1e5;
 const offset=[2,5,9,12,16,19,23,26];
 function arm(e,f,i,j){
   const z=e>>offset[i]&7,b=1<<i;
   if((f&b)&&!(z&4))throw "broken flag";
   return z+8*((f&b)?(j&(b<<8)?3:j&b?2:1):0)
 }
 function cent(e,f,i,j){
   const x=arm(e,f,2*i,j),y=arm(e,f,2*i+1,j);
   return ((x<y?x*32+y:y*32+x)<<1)+(e>>(7*i+1)&1)
 }
 function key(e,f,j){
   const a=cent(e,f,0,j),b=cent(e,f,1,j),c=cent(e,f,2,j),d=cent(e,f,3,j);
   const x=a<b?a*2048+b:b*2048+a,y=c<d?c*2048+d:d*2048+c;
   return 2*(x<y?x*4194304+y:y*4194304+x)+(e&1)
 }
function f(e,a,b,u,m){
 if(!e){if(a||b||u)throw 'stale';return m?0:M}
 if(((b|u)&a)!==(b|u)||(b&u))throw 'role';
 let k=key(e,a,b+(u<<8)),tab=mem[m];
 if(tab.has(k))return tab.get(k);if(tab.size>733000)throw 'cap '+tab.size;
 let t=m===V?0:M;
 if(m===V&&!b&&!u){let r=f(e,a,0,0,R);t=Math.max(0,2+r+(r&1))}
 for(let h=a;h;h&=h-1){
    let x=h&-h,i=31-Math.clz32(x),c=a^x,d=b&~x,s=u&~x,j=+!!(b&x),r=+!!(u&x);
    let price=f(j?e&~hits[30+i]:e,c,d,s,V);
    if(m===R) t=Math.min(t,price-2-j-r);
    else {
      t=Math.max(t,price,2+r+f(e&~hits[ps[i]],c,d,s,V),2-j-r+f(e&~(7<<offset[i]),c,d,s,V));
      if(!j)t=Math.max(t,1+f(e&~hits[ps[i]+2],c,d,s,V))
    }
 }
 for(let v=0;v<(m===R?30:38);v++){
   let w=e&~hits[v];if(w===e||special[v]&a||(v>=30&&(fl[v]&b)))continue;
   let c=a&~fl[v],d=b&~fl[v],s=u&~fl[v],j=+!!(fl[v]&b),z=f(w,c,d,s,V);
   if(m===R)t=Math.min(t,z-j);else t=Math.max(t,Math.min(1+z,4+f(w,c,d,s,R))-j);
 }
 if(t===M)throw 'no move';
 if(m===V){minV=Math.min(minV,t);maxV=Math.max(maxV,t)}else{minR=Math.min(minR,t);maxR=Math.max(maxR,t)}
 tab.set(k,t);return t
}
const all=(1<<29)-1, summary=[],fails=[];
for(let u=0;u<=1;u++){
 let stats=Array.from({length:9-u},()=>[0,0,99,-99]),seen=new Set();
 for(let b=0;b<256;b++){
   if(b&u)continue;
   let c=key(all,255,b+(u<<8));if(seen.has(c))continue;seen.add(c);
   let z=0;for(let h=b;h;h&=h-1)++z;
   let y=f(all,255,b,u,V),lim=26-Math.ceil(z/2),st=stats[z];st[0]++;st[1]+=+(y===lim);st[2]=Math.min(st[2],y);st[3]=Math.max(st[3],y);
   if(y>lim)fails.push([u,b,y,lim]);
 }
 summary.push({roots:seen.size,stats,states:mem.map(x=>x.size)});
}
return {summary,minR,maxR,minV,maxV,fails}
}
const answer=auditEight();
console.log(JSON.stringify(answer));
if(answer.fails.length!==0 || JSON.stringify(answer.summary.map(q=>[q.roots,...q.states]))!==JSON.stringify([[21,301491,301701],[36,700956,701544]])) throw Error("local audit mismatch");
}
// Independent original-closed-neighbourhood implementation; case 2.
{
function auditEight(){
 const es=[[0,15]],ps=[2,5,9,12,17,20,24,27],fl=Array(38).fill(0),special=Array(38).fill(0);
 for(const r of [0,15])for(const x of [r+1,r+8]){
    es.push([r,x]);for(const t of [x+1,x+4])es.push([x,t],[t,t+1],[t+1,t+2])
 }
 const near=Array.from({length:30},(_,i)=>new Set([i]));
 for(const [a,b] of es){near[a].add(b);near[b].add(a)}
 for(let k=0;k<8;k++){
   let p=ps[k];near.push(new Set([p]));fl[p]=fl[p+1]=fl[p+2]=fl[30+k]=special[p+1]=special[p+2]=1<<k;
 }
 const hits=near.map(T=>es.reduce((M,[a,b],i)=>T.has(a)||T.has(b)?M|1<<i:M,0));
const mem=[new Map(),new Map()], R=0,V=1, M=999;let minR=1e5,minV=1e5,maxR=-1e5,maxV=-1e5;
 const offset=[2,5,9,12,16,19,23,26];
 function arm(e,f,i,j){
   const z=e>>offset[i]&7,b=1<<i;
   if((f&b)&&!(z&4))throw "broken flag";
   return z+8*((f&b)?(j&(b<<8)?3:j&b?2:1):0)
 }
 function cent(e,f,i,j){
   const x=arm(e,f,2*i,j),y=arm(e,f,2*i+1,j);
   return ((x<y?x*32+y:y*32+x)<<1)+(e>>(7*i+1)&1)
 }
 function key(e,f,j){
   const a=cent(e,f,0,j),b=cent(e,f,1,j),c=cent(e,f,2,j),d=cent(e,f,3,j);
   const x=a<b?a*2048+b:b*2048+a,y=c<d?c*2048+d:d*2048+c;
   return 2*(x<y?x*4194304+y:y*4194304+x)+(e&1)
 }
function f(e,a,b,u,m){
 if(!e){if(a||b||u)throw 'stale';return m?0:M}
 if(((b|u)&a)!==(b|u)||(b&u))throw 'role';
 let k=key(e,a,b+(u<<8)),tab=mem[m];
 if(tab.has(k))return tab.get(k);if(tab.size>733000)throw 'cap '+tab.size;
 let t=m===V?0:M;
 if(m===V&&!b&&!u){let r=f(e,a,0,0,R);t=Math.max(0,2+r+(r&1))}
 for(let h=a;h;h&=h-1){
    let x=h&-h,i=31-Math.clz32(x),c=a^x,d=b&~x,s=u&~x,j=+!!(b&x),r=+!!(u&x);
    let price=f(j?e&~hits[30+i]:e,c,d,s,V);
    if(m===R) t=Math.min(t,price-2-j);
    else {
      t=Math.max(t,price,2+r+f(e&~hits[ps[i]],c,d,s,V),2-j+f(e&~(7<<offset[i]),c,d,s,V));
      if(!j)t=Math.max(t,1+r+f(e&~hits[ps[i]+2],c,d,s,V))
    }
 }
 for(let v=0;v<(m===R?30:38);v++){
   let w=e&~hits[v];if(w===e||special[v]&a||(v>=30&&(fl[v]&b)))continue;
   let c=a&~fl[v],d=b&~fl[v],s=u&~fl[v],j=+!!(fl[v]&b),z=f(w,c,d,s,V);
   if(m===R)t=Math.min(t,z-j);else t=Math.max(t,Math.min(1+z,4+f(w,c,d,s,R))-j);
 }
 if(t===M)throw 'no move';
 if(m===V){minV=Math.min(minV,t);maxV=Math.max(maxV,t)}else{minR=Math.min(minR,t);maxR=Math.max(maxR,t)}
 tab.set(k,t);return t
}
const all=(1<<29)-1, summary=[],fails=[];
for(let u=1;u<=1;u++){
 let stats=Array.from({length:9-u},()=>[0,0,99,-99]),seen=new Set();
 for(let b=0;b<256;b++){
   if(b&u)continue;
   let z=0;for(let h=b;h;h&=h-1)++z;if(z%2)continue;let c=key(all,255,b+(u<<8));if(seen.has(c))continue;seen.add(c);
   let y=f(all,255,b,u,V),lim=26-Math.ceil(z/2),st=stats[z];st[0]++;st[1]+=+(y===lim);st[2]=Math.min(st[2],y);st[3]=Math.max(st[3],y);
   if(y>lim)fails.push([u,b,y,lim]);
 }
 summary.push({roots:seen.size,stats,states:mem.map(x=>x.size)});
}
return {summary,minR,maxR,minV,maxV,fails}
}
const answer=auditEight();
console.log(JSON.stringify(answer));
if(answer.fails.length!==0 || JSON.stringify(answer.summary.map(q=>[q.roots,...q.states]))!==JSON.stringify([[18,686753,687517]])) throw Error("local audit mismatch");
}
