#pragma once
#include "template/template.hpp"
vec2<ll> SCC(Graph &G){
  ll N=G.size();
  vec seen(N),it(N),st,P;
  vec2 res;
  for(ll s=0;s<N;s++){
    if(seen[s]) continue;
    seen[s]=1;
    st.pb(s);
    while(!st.empty()){
      ll p=st.back();
      if(it[p]==(ll)G[p].size()){
        P.pb(p);
        st.pob();
        continue;
      }
      ll v=G[p][it[p]++].v;
      if(seen[v]) continue;
      seen[v]=1;
      st.pb(v);
    }
  }
  Graph R=G.rev();
  reverse(all(P));
  for(ll s:P){
    if(!seen[s]) continue;
    seen[s]=0;
    st.pb(s);
    res.emplace_back();
    while(!st.empty()){
      ll p=st.back();
      st.pob();
      res.back().pb(p);
      for(ll v:R[p]){
        if(!seen[v]) continue;
        seen[v]=0;
        st.pb(v);
      }
    }
  }
  return res;
}
