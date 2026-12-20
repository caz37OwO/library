#include "template/template.hpp"
vec<ll> get_dist_weighted(gvec2 &G,ll s=0){
  ll N=(ll)G.size();
  vec D(N,INF);
  D[s]=0;
  pque<tup2<ll>> Dijk;
  Dijk.push(tup(0,s));
  while(!Dijk.empty()){
    auto [d,p]=Dijk.top();
    Dijk.pop();
    if(D[p]!=d) continue;
    for(auto e:G[p]){
      if(!chmin(D[e.to],D[p]+e.w)) continue;
      Dijk.push(tup(D[e.to],e.to));
    }
  }
  return D;
}