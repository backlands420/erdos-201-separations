// ./climb a M seconds symmetric(0/1) seed startlen [seed set...]. Built with clang; the few libc functions used are declared by hand.
// largest sets A of integers in [0,M) whose largest 3-AP-free subset has size <= a. Hill climb.
typedef unsigned long long u64; typedef unsigned __int128 u128;
int printf(const char*,...); int atoi(const char*); int fflush(void*); long clock(void);
static u64 rs=88172645463325252ULL; static u64 rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int pop(u128 x){return __builtin_popcountll((u64)x)+__builtin_popcountll((u64)(x>>64));}
static int ctz(u128 x){u64 l=(u64)x;return l?__builtin_ctzll(l):64+__builtin_ctzll((u64)(x>>64));}
#define B(i) (((u128)1)<<(i))
static int f[129]; static int el[64]; static u128 full; static long long nodes;
// can we add `need` more elements from cand (ascending), chosen el[0..d-1]?
static int rec(u128 cand,int d,int need){
  nodes++;
  if(need==0) return 1;
  while(cand){
    int c=pop(cand); if(c<need) return 0;
    int x=ctz(cand); if(f[x]<need) return 0;
    cand&=cand-1;
    u128 nc=cand;
    for(int i=0;i<d;i++){int z=2*x-el[i]; if(z<128) nc&=~B(z);}
    el[d]=x;
    if(rec(nc,d+1,need-1)) return 1;
  }
  return 0;
}
// alpha(A), stops and returns cap+1 as soon as alpha > cap
static int alpha(u128 A,int M,int cap){
  int best=0; for(int i=M;i<129;i++) f[i]=0;
  for(int x=M-1;x>=0;x--){
    if(A&B(x)){
      // does a set of size best+1 exist starting with x?
      f[x]=best+1; u128 cand=x==127?0:(A>>(x+1))<<(x+1);
      el[0]=x;
      if(rec(cand,1,best)) best++;
      if(best>cap) return best;
    }
    f[x]=best;
  }
  return best;
}
int main(int c,char**v){
  int a=atoi(v[1]),M=atoi(v[2]),T=atoi(v[3]),sym=atoi(v[4]); rs^=(u64)atoi(v[5])*0x9E3779B97F4A7C15ULL; int st=c>6?atoi(v[6]):0;
  if(T==0){ // check interval 0..M-1
    printf("interval %d alpha %d nodes %lld\n",M,alpha(M==128?~(u128)0:B(M)-1,M,99),nodes); return 0;}
  u128 seed=0; for(int i=7;i<c;i++) seed|=B(atoi(v[i])); int bestn=seed?pop(seed):0; long t0=clock(); 
  while((clock()-t0)/1000<T){
    u128 A=0; int len=st?st:(int)(M/4+rnd()%(M/2)); int lo=(M-len)/2; for(int i=0;i<len;i++)A|=B(lo+i);
    if(rnd()%3){ A=0; int q=M/4+rnd()%(M/4); int t=rnd()%(q); int ce=(M-1)/2; for(int i=-q;i<=q;i++){int z=ce+i; if(z<0||z>=M)continue; int ab=i<0?-i:i; if(((i+q)&1)==0||ab<=t)A|=B(z);} }
    if(seed){A=seed; int sp=M; while(sp>0&&!(A&B(sp-1)))sp--; A<<=(M-sp)/2;}
    while(alpha(A,M,a)>a){ int k=rnd()%M; A&=~B(k); if(sym)A&=~B(M-1-k);}
    int stall=0,cur=pop(A); u128 keep=A;
    while(stall<400&&(clock()-t0)/1000<T){
      int perm[128],n=0; for(int i=0;i<(sym?(M+1)/2:M);i++) if(!(A&B(i))) perm[n++]=i;
      for(int i=n-1;i>0;i--){int j=rnd()%(i+1),t=perm[i];perm[i]=perm[j];perm[j]=t;}
      for(int i=0;i<n;i++){u128 N=A|B(perm[i]); if(sym)N|=B(M-1-perm[i]); if(alpha(N,M,a)<=a)A=N;}
      int p=pop(A);
      if(p>bestn){bestn=p; printf("a=%d n=%d t=%ld :",a,p,(clock()-t0)/1000); int b=ctz(A); for(int i=b;i<M;i++)if(A&B(i))printf(" %d",i-b); printf("\n"); fflush(0);}
      if(p>=cur){ if(p>cur)stall=0; else stall++; cur=p; keep=A;} else {stall++; A=keep;}
      int r=1+rnd()%4; for(int i=0;i<r;i++){int k; do k=rnd()%M; while(!(A&B(k))); A&=~B(k); if(sym)A&=~B(M-1-k); if(!A)break;}
    }
  }
  printf("best a=%d M=%d sym=%d n=%d\n",a,M,sym,bestn); return 0;
}
