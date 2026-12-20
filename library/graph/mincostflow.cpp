#include "template/template.hpp"
struct MCF{
  struct Edge_MCF{
    ll to,rev,cap,cost;
  };
  ll N;
  vec2<Edge_MCF> G;
  vec<ll> h,dist,prevv,preve;
  bool initialized=false;
  MCF(ll n):N(n),G(n),h(n,0),dist(n),prevv(n),preve(n){}
  ll add(ll from,ll to,ll cap,ll cost){
    ll a=G[from].size(),b=G[to].size();
    if(from==to) b++;
    ll f=initialized&&cost+h[from]-h[to]<0?cap:0;
    G[from].pb({to,b,cap-f,cost}),G[to].pb({from,a,f,-cost});
    if(!f||from==to) return (__int128_t)f*cost;
    auto [flowed,res]=flow(to,from,f);
    return res+(__int128_t)f*cost;
  }
  tup2<ll> min_cost_flow(ll s,ll t,ll f){
    if(!initialized) init();
    auto [flowed,res]=flow(s,t,f);
    return tup(flowed,(ll)res);
  }
  void init(){
    for(ll step=0;step<N;step++){
      bool update=false;
      for(ll v=0;v<N;v++){
        for(auto &e:G[v]){
          if(e.cap>0&&h[e.to]>h[v]+e.cost){
            h[e.to]=h[v]+e.cost;
            update=true;
          }
        }
      }
      if(update) continue;
      initialized=true;
      return;
    }
  }
  bool dijkstra(ll s,ll t){
    pque<tup2<ll>> pq;
    dist.assign(N,INF);
    dist[s]=0;
    pq.push(tup(0LL,s));
    while(!pq.empty()){
      auto [d,v]=pq.top();
      pq.pop();
      if(d!=dist[v]) continue;
      if(v==t) break;
      for(ll i=0;i<(ll)G[v].size();i++){
        auto &e=G[v][i];
        if(!e.cap) continue;
        ll nd=d+e.cost+h[v]-h[e.to];
        if(!chmin(dist[e.to],nd)) continue;
        prevv[e.to]=v,preve[e.to]=i;
        pq.push(tup(nd,e.to));
      }
    }
    if(dist[t]==INF) return false;
    for(ll v=0;v<N;v++) if(dist[v]<dist[t]) h[v]+=dist[v]-dist[t];
    return true;
  }
  tuple<ll,__int128_t> flow(ll s,ll t,ll f){
    ll flowed=0;
    __int128_t res=0;
    while(flowed<f&&dijkstra(s,t)){
      ll d=f-flowed;
      for(ll v=t;v!=s;v=prevv[v]){
        auto &e=G[prevv[v]][preve[v]];
        d=min(d,e.cap);
      }
      for(ll v=t;v!=s;v=prevv[v]){
        auto &e=G[prevv[v]][preve[v]];
        e.cap-=d;
        G[v][e.rev].cap+=d;
      }
      flowed+=d;
      res+=(__int128_t)d*(h[t]-h[s]);
    }
    return tup(flowed,res);
  }
};