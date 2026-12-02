// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/ordered_set
#include "test/template.hpp"
#include "src/data-structure/pbds.hpp"

int main() {
   cin.tie(0)->sync_with_stdio(0);

   ll N, Q;
   cin >> N >> Q;

   TreeSet<ll> s;
   rep(i, 0, N) {
      ll a;
      cin >> a;
      s.insert(a);
   }
   while(Q--) {
      ll t, x;
      cin >> t >> x;
      if(t == 0) s.insert(x);
      if(t == 1) s.erase(x);
      if(t == 2) {
         auto it = s.find_by_order(x - 1);
         cout << (it == s.end() ? -1 : *it) << '\n';
      }
      if(t == 3) cout << s.order_of_key(x + 1) << '\n';
      if(t == 4) {
         auto it = s.upper_bound(x);
         cout << (it == s.begin() ? -1 : *prev(it)) << '\n';
      }
      if(t == 5) {
         auto it = s.lower_bound(x);
         cout << (it == s.end() ? -1 : *it) << '\n';
      }
   }
}
