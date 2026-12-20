#pragma once
#include "library/geometry/polygon.cpp"
#include "library/geometry/convex_hull.cpp"
struct ConvexPolygon{
  private:
  vec<Point> p;
  public:
  ConvexPolygon()=default;
  explicit ConvexPolygon(const vec<Point>& v):p(convex_hull(v)){}
  ll size()const{return p.size();}
  const Point& operator[](ll i)const{return p[i];}
  const vec<Point>& points()const{return p;}
  Segment edge(ll i)const{return {p[i],p[(i+1)%size()]};}
};
inline ll area2(const ConvexPolygon& p){return area2(p.points());}
inline ll contains(const ConvexPolygon& p,Point q){
  ll l=1,r=p.size()-1;
  if(r<2) return contains(p.points(),q);
  ll a=orient(p[0],p[l],q),b=orient(p[0],p[r],q);
  if(a<0||b>0) return -1;
  if(!a) return p.edge(0).on(q)?0:-1;
  if(!b) return p.edge(r).on(q)?0:-1;
  while(r-l>1){
    ll m=(l+r)/2;
    if(orient(p[0],p[m],q)>=0) l=m;
    else r=m;
  }
  return orient(p[l],p[r],q);
}
