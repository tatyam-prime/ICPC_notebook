// input : N * M cost matrix (bipartite graph)
// output : {cost, matching} size-N matching with minimum cost
// constraint : N <= M, time : O(N^2 M)
auto hungarian(V<V<ll>> a) {
   ll n = sz(a), m = sz(a[0]);
   assert(n <= m);
   V<ll> u(n), v(m + 1), p(m + 1, -1), r(n);
   rep(i, 0, n) {
      V<ll> d(m + 1, INF), pre(m + 1), vis(m + 1);
      ll c = m;
      p[m] = i;
      while(p[c] >= 0) {
         vis[c] = 1;
         ll x = p[c], e = INF, y = 0;
         rep(j, 0, m) if(!vis[j]) {
            if(chmin(d[j], u[x] + v[j] + a[x][j])) pre[j] = c;
            if(chmin(e, d[j]) || d[j] == e && p[j] < 0) y = j;
         }
         rep(j, 0, m + 1) {
            if(vis[j]) u[p[j]] -= e, v[j] += e;
            else d[j] -= e;
         }
         c = y;
      }
      for(; c < m; c = pre[c]) p[c] = p[pre[c]];
   }
   rep(j, 0, m) if(p[j] >= 0) r[p[j]] = j;
   return pair{v[m], r};
}
