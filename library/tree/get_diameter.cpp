#pragma once
#include "template/template.hpp"
#include "library/graph/get_dist.cpp"
tup3<ll> get_diameter(Graph &G){
  if(!G.size()) return tup(-1,-1,0);
  vec D=get_dist(G,0);
  ll p=max_element(all(D))-D.begin();
  D=get_dist(G,p);
  ll q=max_element(all(D))-D.begin();
  return tup(p,q,D[q]);
}
