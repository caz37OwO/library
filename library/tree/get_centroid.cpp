#pragma once
#include "template/template.hpp"
vec<ll> get_cent(Graph &G){
  ll N=G.size();
  vec<ll> centroids,sz(N,0);
  auto dfs=[&](this auto dfs,ll p,ll pre)->void{
    sz[p]=1;
    bool is_cen=true;
    for(auto e:G[p]){
      if(e.v==pre) continue;
      dfs(e.v,p);
      sz[p]+=sz[e.v];
      if(2*sz[e.v]>N) is_cen=false;
    }
    if(2*(N-sz[p])>N) is_cen=false;
    if(is_cen) centroids.pb(p);
  };
  if(N) dfs(0,-1);
  return centroids;
}
vec2<ll> decomp(Graph &G,ll u){
  vec2<ll> res;
  auto dfs=[&](this auto dfs,ll p,ll pre)->void{
    res.back().pb(p);
    for(auto e:G[p]) if(e.v!=pre) dfs(e.v,p);
  };
  for(auto e:G[u]){
    res.pb({});
    dfs(e.v,u);
  }
  return res;
}
