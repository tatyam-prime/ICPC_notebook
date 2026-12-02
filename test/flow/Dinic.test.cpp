// competitive-verifier: STANDALONE
#include "test/template.hpp"
#include "src/flow/Dinic.hpp"

struct Edge {
   ll a, b, x, y, i;
};

// 容量 cap の辺集合に対する最小 s-t カットを全探索で求める
ll brute(ll n, ll s, ll t, const V<Edge>& es) {
   ll ans = INF;
   rep(S, 0, 1LL << n) {
      if(!(S >> s & 1) || (S >> t & 1)) continue;
      ll cut = 0;
      for(auto [a, b, x, y, i] : es) {
         if((S >> a & 1) && !(S >> b & 1)) cut += x;
         if((S >> b & 1) && !(S >> a & 1)) cut += y;
      }
      chmin(ans, cut);
   }
   return ans;
}

// flow(s, t, ...) の直後の状態が，(流量の合計の上限を lim として) 流量 f の流れになっているか確かめる
void check(Dinic& mf, ll n, ll s, ll t, const V<Edge>& es, ll f, ll lim = INF) {
   ll mx = brute(n, s, t, es);
   assert(f == min(mx, lim));
   // 容量制約と流量保存則
   V<ll> net(n);
   for(auto [a, b, x, y, i] : es) {
      ll c1 = mf.g[a][i].c, c2 = mf.g[b][mf.g[a][i].rev].c;
      assert(mf.g[a][i].to == b);
      if(a != b) assert(c1 + c2 == x + y);
      assert(0 <= c1 && c1 <= x + y);
      ll d = x - c1;  // a -> b の流量
      net[a] -= d;
      net[b] += d;
   }
   rep(v, 0, n) assert(net[v] == (v == s ? -f : v == t ? f : 0));
   // lv[s] < 0 iff 最大流に達している
   assert((mf.lv[s] < 0) == (f == mx));
   if(mf.lv[s] >= 0) return;
   // 最小カット
   assert(mf.lv[t] >= 0);
   ll cut = 0;
   for(auto [a, b, x, y, i] : es) {
      if(mf.lv[a] < 0 && mf.lv[b] >= 0) cut += x;
      if(mf.lv[b] < 0 && mf.lv[a] >= 0) cut += y;
   }
   assert(cut == f);
}

int main() {
   mt19937_64 rnd(0x9e3779b97f4a7c15);
   auto rand = [&](ll lo, ll hi) { return ll(rnd() % (hi - lo + 1)) + lo; };

   rep(iteration, 0, 30000) {
      ll n = rand(2, 8), m = rand(0, 20), C = rand(0, 1) ? 1 : rand(1, 1e12);
      ll s = rand(0, n - 1), t = rand(0, n - 2);
      if(t >= s) t++;
      Dinic mf(n);
      V<Edge> es;
      auto add = [&] {
         ll a = rand(0, n - 1), b = rand(0, n - 1);
         ll x = rand(0, C), y = rand(0, 2) ? 0 : rand(0, C);
         es.push_back({a, b, x, y, mf.add(a, b, x, y)});
      };
      // 上限付きで何回か流してから，流せるだけ流す
      ll f = 0;
      auto run = [&] {
         rep(i, 0, rand(0, 3)) {
            ll lim = rand(0, 3 * C), f0 = f;
            f += mf.flow(s, t, lim);
            check(mf, n, s, t, es, f, f0 + lim);
         }
         f += mf.flow(s, t);
         check(mf, n, s, t, es, f);
      };
      rep(i, 0, m) add();
      run();

      // 辺を追加して流し直す
      rep(i, 0, rand(1, 5)) add();
      run();

      // 辺の容量を増やして流し直す
      rep(i, 0, rand(1, 3)) {
         auto& [a, b, x, y, j] = es[rand(0, sz(es) - 1)];
         if(a == b) continue;
         ll dx = rand(0, C), dy = rand(0, C);
         mf.g[a][j].c += dx;
         mf.g[b][mf.g[a][j].rev].c += dy;
         x += dx;
         y += dy;
      }
      run();
   }
   puts("Hello World");
}
