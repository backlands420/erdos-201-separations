// Russian-doll exact alpha. Bound: exact alpha of the available part of each third (full lookup tables) and exact alpha of suffixes.
require('os').setPriority(19);
const fs=require('fs');
function table(els){const w=els.length,S=1<<w,T=new Int8Array(S);const ix=new Map(els.map((e,i)=>[e,i]));
 // pairs[b] = pair masks (y,z) such that {els[b],y,z} is a 3-AP with b the top index
 const P=els.map((x,b)=>{const r=[];for(let j=0;j<b;j++)for(let i=0;i<j;i++)if(els[i]+x===2*els[j])r.push((1<<i)|(1<<j));return r;});
 // free sets get size, others -1
 for(let b=0;b<w;b++){const B=1<<b,p=P[b],n=p.length;for(let s=0;s<B;s++){let v=T[s];if(v>=0){v++;for(let k=0;k<n;k++)if((s&p[k])===p[k]){v=-1;break;}}T[s|B]=v;}}
 for(let b=0;b<w;b++){const B=1<<b;for(let s=0;s<S;s++)if((s&B)&&T[s^B]>T[s])T[s]=T[s^B];}
 return T;}
function solve(A,verbose){A=[...new Set(A)].sort((a,b)=>a-b);const n=A.length,W=Math.ceil(n/3);
 const idx=new Map(A.map((e,i)=>[e,i]));const T=[0,1,2].map(k=>table(A.slice(k*W,(k+1)*W)));const [T0,T1,T2]=T;
 const third=new Int16Array(n*n).fill(-1);for(let i=0;i<n;i++)for(let j=i+1;j<n;j++){const q=idx.get(2*A[j]-A[i]);if(q!==undefined)third[i*n+j]=q;}
 const f=new Int8Array(n+1);const ch=new Int16Array(n);let nodes=0,best=null;
 function rec(a,b,c,d,need){ // d chosen so far, need more elements from masks a,b,c (all indices > last chosen)
  nodes++;if(need===0){best=Array.from(ch.subarray(0,d),i=>A[i]);return true;}
  for(;;){const t2=T2[c],t12=T1[b]+t2;if(T0[a]+t12<need)return false;
   let x;if(a){x=31-Math.clz32(a&-a);}else if(b){x=W+31-Math.clz32(b&-b);}else if(c){x=2*W+31-Math.clz32(c&-c);}else return false;
   if(f[x]<need)return false;
   if(x<W)a&=a-1;else if(x<2*W)b&=b-1;else c&=c-1;
   let a2=a,b2=b,c2=c;for(let k=0;k<d;k++){const q=third[ch[k]*n+x];if(q>=0){if(q<W)a2&=~(1<<q);else if(q<2*W)b2&=~(1<<(q-W));else c2&=~(1<<(q-2*W));}}
   ch[d]=x;if(rec(a2,b2,c2,d+1,need-1))return true;}
 }
 const full=k=>(1<<Math.max(0,Math.min(W,n-k*W)))-1;let wit=null;
 for(let i=n-1;i>=0;i--){const t=Date.now();const k=f[i+1];let m=[full(0),full(1),full(2)];
  for(let j=0;j<=i;j++)m[Math.floor(j/W)]&=~(1<<(j%W));
  ch[0]=i;f[i]=127;const ok=rec(m[0],m[1],m[2],1,k);f[i]=ok?k+1:k;if(ok)wit=best;
  if(verbose&&Date.now()-t>5000)console.log('  suffix',n-i,'alpha',f[i],((Date.now()-t)/1000).toFixed(1)+'s');}
 return {n,f:Array.from(f),alpha:f[0],wit,nodes};}
function naive(A){const n=A.length;let best=0;(function r(i,S){if(i===n){best=Math.max(best,S.length);return;}r(i+1,S);for(let a=0;a<S.length;a++)for(let b=a+1;b<S.length;b++)if(S[a]+A[i]===2*S[b])return;r(i+1,[...S,A[i]]);})(0,[]);return best;}
function chk(S,A){const s=new Set(S);for(const y of S)for(const x of S)if(x!==y&&s.has(2*y-x))return false;return S.every(e=>A.includes(e));}
const mode=process.argv[2];
if(mode==='self'){let bad=0;for(let t=0;t<300;t++){const n=3+Math.floor(Math.random()*16),s=new Set();while(s.size<n)s.add(Math.floor(Math.random()*30));const A=[...s].sort((a,b)=>a-b);const r=solve(A);if(r.alpha!==naive(A)||!chk(r.wit,A))bad++;}console.log('selftest 300 random sets, mismatches',bad);}
else if(mode==='R'){const N=+process.argv[3],t=Date.now(),A=Array.from({length:N},(_,i)=>i+1),r=solve(A,true);const R=[];for(let m=1;m<=N;m++)R[m]=r.f[N-m];const first=[];for(let m=1;m<=N;m++)if(m===1||R[m]>R[m-1])first.push(m);console.log('R3',N,'=',r.alpha,'first N:',first.join(','),'R3(41)=',R[41],'wit ok',chk(r.wit,A),r.nodes,(Date.now()-t)/1000+'s');}
else{const J=JSON.parse(fs.readFileSync(__dirname+'/sets.json'));for(const k of process.argv.slice(3)){const A=J[k],t=Date.now();const inc=A.every((e,i)=>Number.isInteger(e)&&(i===0||e>A[i-1]));const r=solve(A,true);console.log('a='+k,'size',A.length,'distinct/sorted',inc,'alpha',r.alpha,r.alpha<=+k?'OK':'FAIL','wit ok',chk(r.wit,A),'nodes',r.nodes,(Date.now()-t)/1000+'s');}}
