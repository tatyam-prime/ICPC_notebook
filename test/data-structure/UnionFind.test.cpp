// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/unionfind
#include "test/template.hpp"
#include "src/data-structure/UnionFind.hpp"

int main() {
   cin.tie(0)->sync_with_stdio(0);

   ll N, Q;
   cin >> N >> Q;

   UF uf(N);
   while(Q--) {
      ll t, u, v;
      cin >> t >> u >> v;
      if(t == 0) uf.unite(u, v);
      else cout << (uf.root(u) == uf.root(v)) << '\n';
   }
}
