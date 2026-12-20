#pragma once
#include "library/geometry/line.cpp"
namespace geo{
  inline i128 gcd128(i128 a,i128 b){
    while(b){
      if(b==-1) return 1;
      a%=b;
      swap(a,b);
    }
    return a<0?sub(0,a):a;
  }
  inline string decimal(i128 x){
    string s;
    bool neg=x<0;
    do{
      s.pb('0'+abs((int)(x%10)));
      x/=10;
    }while(x);
    if(neg) s.pb('-');
    reverse(all(s));
    return s;
  }
}
struct RationalPoint{
  __int128_t x,y,d;
  RationalPoint(__int128_t a,__int128_t b,__int128_t c){
    if(!c) throw domain_error("geometry: zero denominator");
    auto g=geo::gcd128(geo::gcd128(c,a),b);
    if(c<0&&g==1){
      x=geo::sub(0,a),y=geo::sub(0,b),d=geo::sub(0,c);
      return;
    }
    if(c<0) g=-g;
    x=a/g,y=b/g,d=c/g;
  }
  auto operator<=>(const RationalPoint&)const=default;
  friend ostream& operator<<(ostream& os,RationalPoint p){
    return os<<geo::decimal(p.x)<<" "<<geo::decimal(p.y)<<" "<<geo::decimal(p.d);
  }
};
inline optional<RationalPoint> cross_point(Line l,Line m){
  if(parallel(l,m)) return nullopt;
  auto coef=[](Line k){
    auto [x,y]=geo::diff(k.b,k.a);
    auto g=geo::gcd128(x,y);
    return array<__int128_t,3>{-y/g,x/g,geo::det(k.a,k.b)/g};
  };
  auto [a,b,c]=coef(l);
  auto [u,v,w]=coef(m);
  auto x=geo::sub(geo::mul(b,w),geo::mul(c,v));
  auto y=geo::sub(geo::mul(c,u),geo::mul(a,w));
  auto d=geo::sub(geo::mul(a,v),geo::mul(b,u));
  return RationalPoint(x,y,d);
}
namespace geo{
  inline RationalPoint foot(Line l,Point p,ll k){
    auto [a,b]=diff(l.b,l.a);
    auto g=gcd128(a,b);
    if(!g) throw domain_error("geometry: invalid line");
    a/=g,b/=g;
    auto d=add(mul(a,a),mul(b,b));
    auto [x,y]=diff(p,l.a);
    auto t=mul(k,sub(mul(a,y),mul(b,x)));
    return {add(mul(p.x,d),mul(b,t)),sub(mul(p.y,d),mul(a,t)),d};
  }
}
inline RationalPoint projection(Line l,Point p){return geo::foot(l,p,1);}
inline RationalPoint reflection(Line l,Point p){return geo::foot(l,p,2);}
