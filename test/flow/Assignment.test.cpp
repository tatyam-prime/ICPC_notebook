// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/assignment
#include "test/template.hpp"
#include "src/flow/Hungarian.hpp"

int main() {
   cin.tie(0)->sync_with_stdio(0);

   ll N;
   cin >> N;
   V<V<ll>> a(N, V<ll>(N));
   for(auto& v : a)
      for(auto& x : v) cin >> x;
   auto [cost, p] = hungarian(a);
   cout << cost << '\n';
   rep(i, 0, N) cout << p[i] << " \n"[i == N - 1];
}
