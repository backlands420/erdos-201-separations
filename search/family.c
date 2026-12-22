// ./family a best seconds : tries sizes best+1, best+2, ... Built with clang (needs _BitInt).
// largest sets A of integers in [0,M) whose largest 3-AP-free subset has size <= a. Hill climb.
typedef unsigned long long u64; typedef unsigned _BitInt(192) u128;
int printf(const char*,...); int atoi(const char*); int fflush(void*); long clock(void);
static u64 rs=88172645463325252ULL; static u64 rnd(void){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int pop(u128 x){return __builtin_popcountll((u64)x)+__builtin_popcountll((u64)(x>>64))+__builtin_popcountll((u64)(x>>128));}
static int ctz(u128 x){u64 l=(u64)x;if(l)return __builtin_ctzll(l);l=(u64)(x>>64);return l?64+__builtin_ctzll(l):128+__builtin_ctzll((u64)(x>>128));}
#define B(i) (((u128)1)<<(i))
static int f[193]; static int el[64]; static u128 full; static long long nodes;
// can we add `need` more elements from cand (ascending), chosen el[0..d-1]?
static int rec(u128 cand,int d,int need){
  nodes++;
  if(need==0) return 1;
  while(cand){
    int c=pop(cand); if(c<need) return 0;
    int x=ctz(cand); if(f[x]<need) return 0;
    cand&=cand-1;
    u128 nc=cand;
    for(int i=0;i<d;i++){int z=2*x-el[i]; if(z<192) nc&=~B(z);}
    el[d]=x;
    if(rec(nc,d+1,need-1)) return 1;
  }
  return 0;
}
// alpha(A), stops and returns cap+1 as soon as alpha > cap
static int alpha(u128 A,int M,int cap){
  int best=0; for(int i=M;i<193;i++) f[i]=0;
  for(int x=M-1;x>=0;x--){
    if(A&B(x)){
      // does a set of size best+1 exist starting with x?
      f[x]=best+1; u128 cand=x==191?0:(A>>(x+1))<<(x+1);
      el[0]=x;
      if(rec(cand,1,best)) best++;
      if(best>cap) return best;
    }
    f[x]=best;
  }
  return best;
}

// symmetric family about an integer centre: every integer at distance <= r1; one parity class at distance <= r2; then n3 more points on each side with step 4
int main(int c,char**v){ int a=atoi(v[1]),best=atoi(v[2]),T=atoi(v[3]); long t0=clock(); long long tested=0; int ce=95;
 for(int N=best+1;N<=120&&N<=best+2;N++){ int got=0;
  for(int p=0;p<2&&!got;p++) for(int r1=0;2*r1+1<=N&&!got;r1++) for(int r2=r1;r2<=ce&&!got;r2++){
    if((r2+p)&1) continue; u128 A=0; int n=0;
    for(int x=ce-r2;x<=ce+r2;x++){int d=x-ce; if(d<0)d=-d; if(d<=r1||((d+p)&1)==0){A|=B(x);n++;}}
    if(n>N) break; int d=r2+4; while(n+2<=N&&d<=ce){A|=B(ce-d)|B(ce+d);n+=2;d+=4;}
    if(n!=N) continue;
    if((clock()-t0)/1000>=T){printf("a=%d timeout at N=%d best=%d tested=%lld\n",a,N,best,tested);return 0;}
    tested++;
    if(alpha(A,191,a)<=a){got=1;best=N;printf("a=%d n=%d t=%ld :",a,N,(clock()-t0)/1000);int b=ctz(A);for(int i=b;i<191;i++)if(A&B(i))printf(" %d",i-b);printf("\n");fflush(0);}
  }}
 printf("a=%d done best=%d tested=%lld\n",a,best,tested); return 0;}
