#pragma once
#include "library/geometry/line.cpp"
struct Polygon{
  vec<Point> p;
  Polygon()=default;
  Polygon(vec<Point> v):p(move(v)){}
  ll size()const{return p.size();}
  Point& operator[](ll i){return p[i];}
  const Point& operator[](ll i)const{return p[i];}
  Segment edge(ll i)const{return {p[i],p[(i+1)%size()]};}
};
inline ll area2(const vec<Point>& p){
  __int128_t s=0;
  for(ll i=0;i<(ll)p.size();i++) s=geo::add(s,geo::det(p[i],p[(i+1)%p.size()]));
  return geo::narrow(s);
}
inline ll area2(const Polygon& p){return area2(p.p);}
inline ll contains(const vec<Point>& p,Point q){
  ll n=p.size(),f=-1;
  for(ll i=0;i<n;i++){
    auto a=p[i],b=p[(i+1)%n];
    if(Segment{a,b}.on(q)) return 0;
    if(a.y>b.y) swap(a,b);
    if(a.y<=q.y&&q.y<b.y&&orient(a,b,q)>0) f=-f;
  }
  return f;
}
inline ll contains(const Polygon& p,Point q){return contains(p.p,q);}
