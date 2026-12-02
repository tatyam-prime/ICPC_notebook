// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include "src/algorithm/GoldenSearchInt.hpp"

// F_k >= r - l + 2 となる最小の k (F_1 = F_2 = 1) に対して max(k - 2, 2)
ll expected_calls(ll l, ll r) {
   ll a = 1, b = 1, k = 2;
   while(b < r - l + 2) tie(a, b) = pair(b, a + b), k++;
   return max(k - 2, 2LL);
}

// f の最大値を達成する x の範囲が [lo, hi] で，最大値が mx
void verify(ll l, ll r, ll lo, ll hi, auto mx, auto f) {
   ll calls = 0;
   auto [x, fx] = golden(l, r, [&](ll y) {
      ++calls;
      assert(l <= y && y <= r);
      return f(y);
   });
   assert(calls == expected_calls(l, r));
   assert(lo <= x && x <= hi);
   assert(fx == mx);
   assert(fx == f(x));
}

int main() {
   mt19937_64 rnd(0x3c6ef372fe94f82b);
   auto rand = [&](ll lo, ll hi) { return ll(rnd() % (hi - lo + 1)) + lo; };

   // 小さい区間で全探索と比較する
   // f は [l, m] 上で狭義単調増加，[m, r] 上で広義単調減少
   rep(iteration, 0, 200000) {
      ll n = rand(1, 60);
      ll l = rand(-100, 100), r = l + n - 1;
      ll m = rand(l, r);
      V<ll> a(n);
      a[m - l] = rand(-5, 5);
      for(ll i = m - l; i-- > 0;) a[i] = a[i + 1] - rand(1, 3);
      rep(i, m - l + 1, n) a[i] = a[i - 1] - rand(0, 2);
      ll hi = m;
      while(hi < r && a[hi + 1 - l] == a[m - l]) hi++;
      verify(l, r, m, hi, a[m - l], [&](ll x) { return a[x - l]; });
   }

   // 単調な関数
   verify(-3, 7, 7, 7, 7, [](ll x) { return x; });
   verify(-3, 7, -3, -3, 3, [](ll x) { return -x; });
   verify(-3, 7, -3, 7, 42, [](ll) { return 42; });
   verify(5, 5, 5, 5, 42, [](ll) { return 42; });

   // 大きい区間
   rep(iteration, 0, 20000) {
      ll l = rand(-INF, INF), r = rand(-INF, INF);
      if(l > r) swap(l, r);
      ll m = rand(l, r), m2 = rand(m, min(r, m + rand(0, 100)));
      verify(l, r, m, m, 0LL, [=](ll x) { return -abs(x - m); });
      verify(l, r, m, m2, 0LL, [=](ll x) { return x < m ? x - m : x <= m2 ? 0 : m2 - x; });
   }
   verify(-INF, INF, 0, 0, 0LL, [](ll x) { return -abs(x); });
   verify(-INF, INF, INF, INF, INF, [](ll x) { return x; });
   verify(-INF, INF, -INF, -INF, INF, [](ll x) { return -x; });

   // f の値が double でも良い
   verify(-1000, 1000, 314, 314, 0.0, [](ll x) { return -abs(x - 314) / 1000.0; });

   puts("Hello World");
}
