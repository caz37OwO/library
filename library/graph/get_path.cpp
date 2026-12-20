#pragma once
#include "template/template.hpp"
vec<ll> get_path(Graph &G,ll s,ll t){
  vec par(G.size(),-1),res;
  que<ll> BFS;
  par[s]=s;
  BFS.push(s);
  while(!BFS.empty()&&par[t]==-1){
    ll p=BFS.front();
    BFS.pop();
    for(ll v:G[p]){
      if(par[v]!=-1) continue;
      par[v]=p;
      BFS.push(v);
    }
  }
  if(par[t]==-1) return {};
  for(ll p=t;p!=s;p=par[p]) res.pb(p);
  res.pb(s);
  reverse(all(res));
  return res;
}
