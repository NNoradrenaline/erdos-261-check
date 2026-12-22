// Erdos #261, all n<=X at once. State (m,R): R'=2R if 2R<m+1 else 2R-(m+1), at m'=m+1. It does not involve n:
// n enters as state (m=n, R=n). 2R=m' -> success with largest term m'. 2R=m'+1 -> two options:
// keep m' (R'=1), or omit it (R'=m'+1, which one step later is exactly the starting state of the number m'+1).
// Equal states stay equal forever, so paths are merged. Exact integer arithmetic throughout.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <ctime>
using namespace std; typedef uint64_t u64; typedef uint32_t u32;
struct Ev{u32 id,a,b;u64 m;}; // b==~0: merge into a ; a==~0: success ; else split a,b
const u32 NO=~0u;
int main(int c,char**v){
  u64 X=atoll(v[1]),M=atoll(v[2]); const char*out=c>3?v[3]:0; double lim=c>4?atof(v[4]):1e9; clock_t t0=clock();
  vector<int64_t> R; vector<u32> id; vector<Ev> ev; u32 nodes=(u32)X+1; vector<u64> best(X+1,0); // best = largest term, 0 = open
  vector<pair<int64_t,u32>> tmp; u32 pend=NO; u64 m=2, next=2*X, ded=64;
  auto dedupe=[&](){ tmp.clear(); for(size_t i=0;i<R.size();i++)tmp.push_back({R[i],id[i]}); sort(tmp.begin(),tmp.end()); R.clear();id.clear();
    for(auto&p:tmp){ if(!R.empty()&&R.back()==p.first) ev.push_back({p.second,id.back(),NO,m}); else{R.push_back(p.first);id.push_back(p.second);} } };
  auto report=[&](){ dedupe(); best.assign(nodes,0);
    for(size_t k=ev.size();k--;){Ev&e=ev[k]; if(e.a==NO)best[e.id]=e.m; else if(e.b==NO)best[e.id]=best[e.a]; else{u64 p=best[e.a],q=best[e.b]; best[e.id]=!p?q:!q?p:min(p,q);} }
    vector<char> need(nodes,0); u64 open=0,first=0; for(u64 n=3;n<=X&&n<=m;n++) if(!best[n]){need[n]=1;open++;if(!first)first=n;}
    for(auto&e:ev) if(need[e.id]&&e.a!=NO){need[e.a]=1; if(e.b!=NO)need[e.b]=1;}
    if(m>=X){ size_t j=0; for(size_t i=0;i<R.size();i++) if(need[id[i]]){R[j]=R[i];id[j]=id[i];j++;} R.resize(j);id.resize(j); if(pend!=NO&&!need[pend])pend=NO; }
    printf("m=%llu open=%llu smallest_open=%llu paths=%zu events=%zu t=%.1fs\n",(unsigned long long)m,(unsigned long long)open,(unsigned long long)first,R.size(),ev.size(),(clock()-t0)/(double)CLOCKS_PER_SEC); fflush(stdout); return open; };
  while(m<M){
    int64_t q=(int64_t)m+1; size_t N=R.size(); int64_t*r=R.data(); int64_t hit=0;
    for(size_t i=0;i<N;i++){ int64_t x=2*r[i]; x-=q&-(int64_t)(x>=q); r[i]=x; hit|=-(int64_t)(x<=1); }
    m++;
    if(m<=X&&m>=3){R.push_back(m);id.push_back((u32)m);}
    else if(pend!=NO){R.push_back(m);id.push_back(pend);} pend=NO;
    if(hit){ size_t N2=R.size(); for(size_t i=0;i<N2;){
        if(R[i]==0){ev.push_back({id[i],NO,NO,m});R[i]=R.back();id[i]=id.back();R.pop_back();id.pop_back();N2--;}
        else if(R[i]==1){ u32 k=nodes++,s; if(m+1<=X)s=(u32)m+1; else{ if(pend==NO)pend=nodes++; s=pend;} ev.push_back({id[i],k,s,m}); id[i]=k; i++; }
        else i++; } }
    if(m>=ded){dedupe(); ded=m+max<u64>(64,min<u64>(m/64,4096));}
    if(m>=next&&m>X){ u64 o=report(); if(!o)break; next=m*2; if((clock()-t0)/(double)CLOCKS_PER_SEC>lim)break; }
  }
  report();
  if(out){FILE*f=fopen(out,"w"); for(u64 n=3;n<=X;n++)fprintf(f,"%llu %llu\n",(unsigned long long)n,(unsigned long long)best[n]); fclose(f);}
}
