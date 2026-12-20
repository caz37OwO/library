#pragma once
#include "library/geometry/point.cpp"
struct Circle{
  Point p;
  ll r;
  ll contains(Point q)const{
    auto [x,y]=geo::diff(q,p);
    if(x>r||x<-(__int128_t)r||y>r||y<-(__int128_t)r) return -1;
    return geo::sign((__int128_t)r*r-x*x-y*y);
  }
};
