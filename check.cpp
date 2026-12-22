// Independent check, one n at a time, no merging and no shared code with coalesce.cpp.
// Follows n to the claimed largest term M (trying both options at each fork), records the chosen terms a,
// then tests n/2^n = sum a/2^a directly modulo two primes, from the list of terms alone.
#include <cstdio>
#include <vector>
#include <cstdint>
using namespace std; typedef unsigned __int128 L; typedef uint64_t u;
const u P[2]={2305843009213693951ULL,1000000000000000003ULL};
u pw(u b,u e,u p){u r=1;for(;e;e>>=1,b=(L)b*b%p)if(e&1)r=(L)r*b%p;return r;}
struct F{u a,r;size_t w;int b;};
int main(){ u n,M; int ok=0,bad=0; while(scanf("%llu %llu",&n,&M)==2){
  vector<bool> use(M-n+1,false); vector<F> st; u a=n,r=n; bool found=false;   // use[j]: is a=n+j a term
  for(;;){ if(a==M){ if(r==0){found=true;break;} if(st.empty())break; F f=st.back();st.pop_back();a=f.a;r=f.r; use[a-n]=false; continue; }
    a++; u d=2*r; if(d==0){use[a-n]=false;r=0; if(st.empty())break; F f=st.back();st.pop_back();a=f.a;r=f.r;use[a-n]=false;continue;}
    if(d>=a){ if(d==a+1&&a<M) st.push_back({a,d,0,0}); use[a-n]=true; r=d-a; if(r==0&&a!=M){ if(st.empty())break; F f=st.back();st.pop_back();a=f.a;r=f.r;use[a-n]=false; } }
    else {use[a-n]=false; r=d;} }
  bool good=found; u cnt=0; for(int k=0;k<2&&good;k++){ u p=P[k],h=(p+1)/2,x=pw(h,n,p),s=0,t=(L)n*x%p; cnt=0; for(u j=1;j<=M-n;j++){ x=(x&1)?(x>>1)+(p>>1)+1:x>>1; if(use[j]){s=(s+(u)((L)(n+j)*x%p))%p;cnt++;} } good=(s==t)&&cnt>=2; }
  good?ok++:bad++; if(!good||M>10000000)printf("n=%llu M=%llu terms=%llu %s\n",n,M,cnt,good?"OK":"FAIL"); }
  printf("checked ok=%d bad=%d\n",ok,bad); }
