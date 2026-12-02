struct BIT {
   V<ll> a;
   BIT(ll n) : a(n + 1) {}
   void add(ll i, ll x) { // A[i] += x
      for(i++; i < sz(d); i += i & -i) d[i] += x;
   }
   ll sum(ll r) {
      ll s = 0;
      for(; r; r -= r & -r) s += d[r];
      return s;
   }
   ll sum(ll l, ll r) {  // sum of A[l, r)
      return sum(r) - sum(l);
   }
};
