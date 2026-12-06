---
title: LCA (最小共通祖先)
documentation_of: //src/graph/tree/LCA.hpp
---

## 使い方

- `LCA(ll n, V<V<ll>> g, ll r = 0)`：$n$ 頂点の木 $g$ (隣接リスト) に対し，頂点 $r$ を根として，HL 分解する．
    - `g[v]` は親から子への辺だけでもよい
- `ll lca(ll u, ll v)`：$u, v$ の最小共通祖先を返す
- `p[v]`：$v$ の親 (`p[r] = r`)
- `s[v]`：$v$ を根とする部分木の頂点数
- 深さや距離が必要なときは，コメントアウトされている $3$ 行を有効にする
    - `d[v]`：$v$ の根からの距離
    - `ll dist(ll u, ll v)`：$u, v$ 間の距離
- 重み付き木の場合は以下のように

```cpp
d.resize(n);
rep(i, 0, n) for(auto [u, w] : g[q[i]])
   if(u != p[q[i]]) p[u] = q[i], q.push_back(u);
   else d[q[i]] = d[u] + w;
```

## 計算量

- 前計算 $O(n)$ 時間
- `lca`：$O(\log n)$ 時間

## 実装について

- HL 分解 (heavy-light decomposition) を使う
- `q` は BFS 順の頂点列で，これを逆順にたどって部分木のサイズ `s` を求める
- 部分木のサイズが親の半分より大きい子への辺を heavy edge とし，`h[v]` は $v$ から heavy edge を根の方向にたどりきった頂点 (heavy path の先頭)
    - heavy edge でない辺をたどると部分木のサイズが $2$ 倍以上になるので，根までのパス上の heavy path は $O(\log n)$ 個
- `lca(u, v)` では，`h[u] != h[v]` の間，heavy path の先頭の部分木のサイズが小さい方を，先頭の親に移動する
    - 祖先の部分木のほうがサイズが大きいので，深さの代わりに部分木のサイズで比べてよい
    - 同じ heavy path に乗ったら，部分木のサイズが大きい方 (根に近い方) が答え
