// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/lca
#include "test/template.hpp"
#include "src/graph/tree/LCA.hpp"

int main() {
   cin.tie(0)->sync_with_stdio(0);

   ll N, Q;
   cin >> N >> Q;
   V<V<ll>> g(N);
   rep(i, 1, N) {
      ll p;
      cin >> p;
      g[p].push_back(i);
      g[i].push_back(p);
   }
   LCA lca(N, g);
   while(Q--) {
      ll u, v;
      cin >> u >> v;
      cout << lca.lca(u, v) << '\n';
   }
}
