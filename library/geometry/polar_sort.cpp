#pragma once
#include "library/geometry/point.cpp"
struct PolarComp{
  Point o;
  bool operator()(Point a,Point b)const{
    auto u=geo::diff(a,o),v=geo::diff(b,o);
    bool x=u.y<0||(u.y==0&&u.x<0),y=v.y<0||(v.y==0&&v.x<0);
    if(x!=y) return x<y;
    ll c=geo::turn(u,v);
    if(c) return c>0;
    if(a==o||b==o) return a==o&&b!=o;
    return a>o?a<b:a>b;
  }
};
inline void polar_sort(vec<Point>& a,Point o={}){
  sort(all(a),PolarComp{o});
}
inline vec<ll> polar_argsort(const vec<Point>& a,Point o={}){
  vec<ll> id(a.size());
  iota(all(id),0LL);
  PolarComp cmp{o};
  sort(all(id),[&](ll i,ll j){return a[i]==a[j]?i<j:cmp(a[i],a[j]);});
  return id;
}
