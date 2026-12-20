#pragma once
#include "template/template.hpp"
vec<ll> get_dist_weighted(Graph &G,ll s=0){
  ll N=G.size();
  vec D(N,INF);
  D[s]=0;
  pque<tup2<ll>> Dijk;
  Dijk.push(tup(0,s));
  while(!Dijk.empty()){
    auto [d,p]=Dijk.top();
    Dijk.pop();
    if(D[p]!=d) continue;
    for(auto e:G[p]){
      if(e.w>=INF-d) continue;
      if(!chmin(D[e.v],D[p]+e.w)) continue;
      Dijk.push(tup(D[e.v],e.v));
    }
  }
  return D;
}
