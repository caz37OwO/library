#pragma once
#include "library/geometry/point.cpp"
inline vec<ll> convex_hull_idx(const vec<Point>& a,bool keep=false){
  vec<ll> id(a.size());
  iota(all(id),0LL);
  sort(all(id),[&](ll i,ll j){return a[i]==a[j]?i<j:a[i]<a[j];});
  id.erase(unique(all(id),[&](ll i,ll j){return a[i]==a[j];}),id.end());
  ll n=id.size();
  if(n<=2) return id;
  auto chain=[&](ll s){
    vec<ll> v;
    for(ll i:id){
      while(v.size()>=2){
        ll f=s*orient(a[v[v.size()-2]],a[v.back()],a[i]);
        if(f>0||(keep&&f==0)) break;
        v.pob();
      }
      v.pb(i);
    }
    return v;
  };
  auto l=chain(1),r=chain(-1);
  if(keep&&l==r) return l;
  for(ll i=(ll)r.size()-2;i>0;i--) l.pb(r[i]);
  return l;
}
inline vec<Point> convex_hull(const vec<Point>& a,bool keep=false){
  vec<Point> h;
  for(ll i:convex_hull_idx(a,keep)) h.pb(a[i]);
  return h;
}
