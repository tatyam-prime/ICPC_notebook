// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include "src/graph/tree/LCA.hpp"

int main() {
   mt19937_64 rnd(0x9e3779b97f4a7c15);
   auto rand = [&](ll lo, ll hi) { return ll(rnd() % (hi - lo + 1)) + lo; };

   rep(iteration, 0, 10000) {
      ll n = rand(1, 40), r = rand(0, n - 1), type = rand(0, 4), directed = rand(0, 1);
      // パス・スター・ランダム・細長い木・完全二分木を，頂点番号をシャッフルして作る
      V<ll> id(n);
      iota(id.begin(), id.end(), 0);
      shuffle(id.begin(), id.end(), rnd);
      // directed なら，親から子への辺だけを入れる
      if(directed) r = id[0];
      V<V<ll>> g(n);
      rep(i, 1, n) {
         ll j = vector<ll>{i - 1, 0, rand(0, i - 1), max(0LL, i - rand(1, 3)), (i - 1) / 2}[type];
         g[id[j]].push_back(id[i]);
         if(!directed) g[id[i]].push_back(id[j]);
      }
      each(v, g) shuffle(v.begin(), v.end(), rnd);
      LCA lca(n, g, r);

      // 愚直に親・深さ・部分木のサイズを求める
      V<ll> par(n, -1), dep(n), sub(n, 1), q{r};
      par[r] = r;
      rep(i, 0, n) each(u, g[q[i]]) if(par[u] < 0) par[u] = q[i], dep[u] = dep[q[i]] + 1, q.push_back(u);
      for(ll i = n; --i;) sub[par[q[i]]] += sub[q[i]];
      assert(lca.p == par && lca.s == sub);

      rep(u, 0, n) rep(v, 0, n) {
         ll a = u, b = v;
         while(a != b) {
            if(dep[a] < dep[b]) swap(a, b);
            a = par[a];
         }
         assert(lca.lca(u, v) == a);
      }
   }
   puts("Hello World");
}
