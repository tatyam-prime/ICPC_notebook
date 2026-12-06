// HLD-based LCA
// g: V<V<ll>> の隣接リスト
struct LCA {
   V<ll> p, s, h;
   // V<ll> d; ← dist 関数が欲しい場合
   LCA(ll n, auto& g, ll r = 0) : p(n, r), s(n, 1), h(n, r) {
      V<ll> q{r};
      rep(i, 0, n) each(u, g[q[i]]) if(u != p[q[i]]) p[u] = q[i], q.push_back(u);
      for(ll i = n; --i;) s[p[q[i]]] += s[q[i]];
      each(v, q) h[v] = s[v] * 2 > s[p[v]] ? h[p[v]] : v;
      // d.resize(n); rep(i, 1, n) d[q[i]] = d[p[q[i]]] + 1;
   }
   ll lca(ll u, ll v) {
      while(h[u] != h[v]) s[h[u]] > s[h[v]] ? v = p[h[v]] : u = p[h[u]];
      return s[u] > s[v] ? u : v;
   }
   // ll dist(ll u, ll v) { return d[u] + d[v] - 2 * d[lca(u, v)]; }
};
