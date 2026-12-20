#pragma once
#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;

using ll=long long;
using ldub=long double;
using lldub=__float128;
using str=string;

using mint=modint;
using mint998=modint998244353;
using mint107=modint1000000007;

template<class T=ll>
using tup2=tuple<type_identity_t<T>,type_identity_t<T>>;
template<class T=ll>
using tup3=tuple<type_identity_t<T>,type_identity_t<T>,type_identity_t<T>>;
template<class T=ll>
using tup4=tuple<type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>>;
template<class T=ll>
using tup5=tuple<type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>>;
template<class T=ll>
using tup6=tuple<type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>>;
template<class T=ll>
using tup7=tuple<type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>,type_identity_t<T>>;

template<class T=ll>
using vec=vector<type_identity_t<T>>;
template<class T=ll>
using vec2=vector<vec<T>>;
template<class T=ll>
using vec3=vector<vec2<T>>;
template<class T=ll>
using vec4=vector<vec3<T>>;
template<class T=ll>
using vec5=vector<vec4<T>>;
template<class T=ll>
using vec6=vector<vec5<T>>;

template<class T=ll>
using que=queue<type_identity_t<T>>;
template<class T=ll>
using Pque=priority_queue<type_identity_t<T>>;
template<class T=ll>
using pque=priority_queue<type_identity_t<T>,vector<type_identity_t<T>>,greater<type_identity_t<T>>>;

template<class T>
bool chmax(T &a,T b){if(a<b){a=b;return 1;}return 0;}
template<class T>
bool chmin(T &a,T b){if(b<a){a=b;return 1;}return 0;}

#define pb push_back
#define pf push_front
#define pob pop_back
#define pof pop_front
#define ins insert
#define tup make_tuple
#define low lower_bound
#define pops(a) __builtin_popcountll(a)
#define ctz(a) __builtin_ctzll(a)
#define all(v) v.begin(),v.end()
#define rall(v) v.rbegin(),v.rend()
#define nperm(v) next_permutation(all(v))
#define Yes cout << "Yes" << endl
#define No cout << "No" << endl
#define YN(f) cout << ((f)?"Yes":"No") << endl

const int IINF=2e9;
const ll INF=4e18;

struct Edge{
  ll u,v,w=1,num=-1;
  operator ll(){return v;}
};
struct Graph{
  vec2<Edge> G;
  vec<Edge> E;
  Graph(){}
  Graph(ll N):G(N){}
  ll size(){return (ll)G.size();}
  ll size_edge(){return (ll)E.size();}
  vec<Edge>& operator[](ll v){return G[v];}
  ll add_vertex(){
    G.emplace_back();
    return size()-1;
  }
  ll add_edge(ll u,ll v,ll w=1){
    ll sz_e=size_edge();
    E.pb({u,v,w,sz_e});
    G[u].pb({u,v,w,sz_e});
    G[v].pb({v,u,w,sz_e});
    return sz_e;
  }
  ll add_arc(ll u,ll v,ll w=1){
    ll sz_e=size_edge();
    E.pb({u,v,w,sz_e});
    G[u].pb({u,v,w,sz_e});
    return sz_e;
  }
  Graph rev(){
    Graph R(size());
    for(auto e:E) R.E.pb({e.v,e.u,e.w,e.num});
    for(auto &es:G) for(auto e:es) R[e.v].pb({e.v,e.u,e.w,e.num});
    return R;
  }
};

#ifndef LOCAL
#define debug(x)
#endif

// ===

// ===

