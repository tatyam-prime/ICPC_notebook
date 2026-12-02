// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include "src/flow/Hungarian.hpp"

// 行 0, 1, ..., i - 1 を列の集合 S に割り当てるときの最小コストを bit DP で求める
ll brute(const V<V<ll>>& a) {
   ll n = sz(a), m = sz(a[0]);
   V<ll> dp(1LL << m, INF);
   dp[0] = 0;
   rep(S, 0, 1LL << m) {
      ll i = popcount(uint64_t(S));
      if(i >= n || dp[S] == INF) continue;
      rep(j, 0, m) if(!(S >> j & 1)) chmin(dp[S | 1LL << j], dp[S] + a[i][j]);
   }
   ll ans = INF;
   rep(S, 0, 1LL << m) if(popcount(uint64_t(S)) == n) chmin(ans, dp[S]);
   return ans;
}

int main() {
   mt19937_64 rnd(0x9e3779b97f4a7c15);
   auto rand = [&](ll lo, ll hi) { return ll(rnd() % (hi - lo + 1)) + lo; };

   rep(iteration, 0, 100000) {
      ll m = rand(1, 9), n = rand(1, m);
      // 同じ値が多い場合・負の値・大きな値を試す
      ll C = vector<ll>{1, 3, 10, ll(1e9), ll(1e12)}[rand(0, 4)];
      ll lo = rand(0, 1) ? 0 : -C;
      V<V<ll>> a(n, V<ll>(m));
      for(auto& v : a)
         for(auto& x : v) x = rand(lo, C);
      auto [cost, r] = hungarian(a);
      // r は単射で，そのコストが cost に一致し，最小である
      assert(sz(r) == n);
      V<ll> used(m);
      ll sum = 0;
      rep(i, 0, n) {
         assert(0 <= r[i] && r[i] < m && !used[r[i]]);
         used[r[i]] = 1;
         sum += a[i][r[i]];
      }
      assert(sum == cost);
      assert(cost == brute(a));
   }
   puts("Hello World");
}
