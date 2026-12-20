#pragma once
#include "template/template.hpp"
vec<ll> get_centroid_tree(Graph &G){
  ll N=G.size();
  vec<ll> par(N,-1),sz(N);
  vec<bool> used(N);
  auto get_sz=[&](this auto get_sz,ll p,ll pre)->void{
    sz[p]=1;
    for(auto e:G[p]){
      if(e.v==pre||used[e.v]) continue;
      get_sz(e.v,p);
      sz[p]+=sz[e.v];
    }
  };
  auto get_cent=[&](this auto get_cent,ll p,ll pre,ll ss)->ll{
    for(auto e:G[p]){
      if(e.v==pre||used[e.v]) continue;
      if(sz[e.v]*2>ss) return get_cent(e.v,p,ss);
    }
    return p;
  };
  auto build=[&](this auto build,ll p,ll pre)->void{
    get_sz(p,-1);
    ll cent=get_cent(p,-1,sz[p]);
    par[cent]=pre,used[cent]=true;
    for(auto e:G[cent]){
      if(!used[e.v]) build(e.v,cent);
    }
  };
  if(N) build(0,-1);
  return par;
};
