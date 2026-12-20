#pragma once
#include "library/geometry/point.cpp"
struct Line{
  Point a,b;
  Point dir(){return b-a;}
  Point normal(){return rot90(dir());}
  ll side(Point p){return orient(a,b,p);}
  bool on(Point p){return side(p)==0;}
};
struct Segment{
  Point a,b;
  Point dir(){return b-a;}
  bool on(Point p){return ccw(a,b,p)==0;}
};
bool parallel(Line l,Line m){return parallel(l.dir(),m.dir());}
bool orthogonal(Line l,Line m){return orthogonal(l.dir(),m.dir());}
bool intersect(Line l,Line m){return !parallel(l,m)||l.on(m.a);}
bool intersect(Line l,Segment s){return l.side(s.a)*l.side(s.b)<=0;}
bool intersect(Segment s,Line l){return intersect(l,s);}
bool proper_intersect(Segment s,Segment t){
  return orient(s.a,s.b,t.a)*orient(s.a,s.b,t.b)<0&&orient(t.a,t.b,s.a)*orient(t.a,t.b,s.b)<0;
}
bool intersect(Segment s,Segment t){
  return s.on(t.a)||s.on(t.b)||t.on(s.a)||t.on(s.b)||proper_intersect(s,t);
}