struct UF {
   V<ll> uf;
   UF(ll n) : uf(n, -1) {}
   ll root(ll i) { return uf[i] < 0 ? i : uf[i] = root(uf[i]); }
   bool unite(ll i, ll j) {
      i = root(i);
      j = root(j);
      if(i == j) return 0;
      if(uf[i] > uf[j]) swap(i, j);
      uf[i] += uf[j];
      uf[j] = i;
      return 1;
   }
   ll size(ll i) { return -uf[root(i)]; }
};
