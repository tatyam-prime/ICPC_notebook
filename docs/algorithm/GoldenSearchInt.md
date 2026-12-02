---
title: 黄金分割探索 (整数)
documentation_of: //src/algorithm/GoldenSearchInt.hpp
---

## 使い方

- `pair<ll, T> golden(ll l, ll r, function<T(ll)> f)`：閉区間 $[l, r]$ 上の整数で定義された関数 $f(x)$ の最大値を達成する $a$ と最大値 $f(a)$ の組を返す．
    - ある $m$ が存在して，$f$ が $[l, m]$ 上で**狭義単調増加**，$[m, r]$ 上で**広義単調減少**であれば，最大値 $(a, f(a))$ が求まる．
- 最小値を求める場合は，`fp < fq` の代わりに `fp > fq` と書けば良い (2 箇所)．

## 計算量

- $F_k \geq r - l + 2$ となる最小の $k$ ($F_1 = F_2 = 1$) に対して，$f$ は $\max(k - 2, 2)$ 回評価される．
    - $r - l + 1 \leq 10^{18}$ のとき $86$ 回以下．
