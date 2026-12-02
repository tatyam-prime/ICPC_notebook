// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/bipartitematching
#include "test/template.hpp"
#include "src/flow/Dinic.hpp"

int main() {
   cin.tie(0)->sync_with_stdio(0);

   ll L, R, M;
   cin >> L >> R >> M;
   ll s = L + R, t = s + 1;
   Dinic mf(t + 1);
   rep(i, 0, L) mf.add(s, i, 1);
   rep(i, 0, R) mf.add(L + i, t, 1);
   V<ll> a(M), b(M), id(M);
   rep(i, 0, M) {
      cin >> a[i] >> b[i];
      id[i] = mf.add(a[i], L + b[i], 1);
   }

   cout << mf.flow(s, t) << '\n';
   rep(i, 0, M) {
      if(mf.g[a[i]][id[i]].c == 0) cout << a[i] << ' ' << b[i] << '\n';
   }
}
