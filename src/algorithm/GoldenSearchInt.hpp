// return {argmax, max}
// f は [l, r] 上で上に単峰であること
auto golden(ll l, ll r, auto f) {
   ll a = l - 1, u = 1, v = 1;
   while(u + v < r - l + 2) tie(u, v) = pair(v, u + v);
   auto g = [&](ll x) { return f(min(a + x, r)); };
   auto fp = g(u), fq = g(v);
   while(v > 2) {
      tie(u, v) = pair(v - u, u);
      // maximize
      if(fp < fq) a += v, fp = fq, fq = g(v);
      else fq = fp, fp = g(u);
   }
   // maximize
   return fp < fq ? pair{a + v, fq} : pair{a + u, fp};
}
