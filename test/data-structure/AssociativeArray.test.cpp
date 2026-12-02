// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/associative_array
#include "test/template.hpp"
#include "src/data-structure/pbds.hpp"

int main() {
   cin.tie(0)->sync_with_stdio(0);

   ll Q;
   cin >> Q;

   HashSet<ll, ll> a;
   while(Q--) {
      ll t, k;
      cin >> t >> k;
      if(t == 0) cin >> a[k];
      else cout << a[k] << '\n';
   }
}
