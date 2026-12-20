#pragma once
#include "template/template.hpp"
struct Point{
  ll x=0,y=0;
  friend auto operator<=>(Point,Point)=default;
  friend Point operator-(Point p){return {-p.x,-p.y};}
  friend Point operator+(Point p,Point q){return {p.x+q.x,p.y+q.y};}
  friend Point operator-(Point p,Point q){return {p.x-q.x,p.y-q.y};}
  friend Point operator*(Point p,ll k){return {p.x*k,p.y*k};}
  friend Point operator*(ll k,Point p){return p*k;}
  friend Point operator/(Point p,ll k){return {p.x/k,p.y/k};}
  Point& operator+=(Point p){return *this=*this+p;}
  Point& operator-=(Point p){return *this=*this-p;}
  Point& operator*=(ll k){return *this=*this*k;}
  Point& operator/=(ll k){return *this=*this/k;}
};
namespace geo{
  using i128=__int128_t;
  ll sign(i128 x){return (x>0)-(x<0);}
  i128 prod(Point a,Point b){return (i128)a.x*b.x+(i128)a.y*b.y;}
  i128 det(Point a,Point b){return (i128)a.x*b.y-(i128)a.y*b.x;}
}
Point rot90(Point p){return {-p.y,p.x};}
ll dot(Point a,Point b){return geo::prod(a,b);}
ll cross(Point a,Point b){return geo::det(a,b);}
ll norm2(Point a){return dot(a,a);}
ll dist2(Point a,Point b){return norm2(a-b);}
ll orient(Point a,Point b,Point c){return geo::sign(geo::det(b-a,c-a));}
ll ccw(Point a,Point b,Point c){
  ll s=orient(a,b,c);
  if(s) return s;
  if(a==b) return a==c?0:-2;
  if(a>b) swap(a,b),s=1;
  if(c<a) return s?-2:2;
  if(c>b) return s?2:-2;
  return 0;
}
bool parallel(Point a,Point b){return geo::det(a,b)==0;}
bool orthogonal(Point a,Point b){return geo::prod(a,b)==0;}
bool same_dir(Point a,Point b){return parallel(a,b)&&geo::prod(a,b)>0;}