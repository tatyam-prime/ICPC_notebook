// O(V^2 E) 時間 / O(FE) 時間 / O(E√E) 時間 (辺容量が定数) / O(k E√V) 時間 (頂点容量の平均が k)
struct Dinic {
   struct E {
      ll to, rev, c;
   };
   V<V<E>> g;
   V<ll> lv, it;
   Dinic(ll n) : g(n), lv(n), it(n) {}
   // a -> b の容量が x; b -> a の容量が y
   // 返り値を i として，g[a][i].c と g[b][g[a][i].rev].c が残余容量
   ll add(ll a, ll b, ll x, ll y = 0) {
      g[a].push_back({b, sz(g[b]), x});
      g[b].push_back({a, sz(g[a]) - 1, y});
      return g[b].back().rev;
   }
   ll dfs(ll v, ll f) {
      if(!lv[v]) return f;
      ll r = 0;
      for(ll& i = it[v]; i < sz(g[v]); i++) {
         auto& [u, k, x] = g[v][i];
         if(!x || lv[u] != lv[v] - 1) continue;
         ll d = dfs(u, min(f - r, x));
         x -= d;
         g[u][k].c += d;
         r += d;
         if(r == f) return r;
      }
      return r;
   }
   // s -> t に f 流す
   // mincut: f = INF で流し，最小カットの s 側 <=> mf.lv[v] < 0
   ll flow(ll s, ll t, ll f = INF) {  // s != t
      ll r = 0;
      while(1) {
         ranges::fill(lv, -1);
         ranges::fill(it, 0);
         lv[t] = 0;
         V<ll> q{t};
         for(ll j = 0; j < sz(q) && lv[s] < 0; j++)
            for(auto [u, k, x] : g[q[j]])
               if(lv[u] < 0 && g[u][k].c) lv[u] = lv[q[j]] + 1, q.push_back(u);
         if(lv[s] < 0 || r == f) return r;
         r += dfs(s, f - r);
      }
   }
};
