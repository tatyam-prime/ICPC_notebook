---
title: Union-Find (Disjoint Set Union)
documentation_of: //src/data-structure/UnionFind.hpp
---

## 使い方

辺の追加と，$2$ 頂点が連結かどうかの判定ができるデータ構造

- `UF(ll n)`：$n$ 頂点 $0$ 辺の無向グラフを作る
- `ll root(ll i)`：頂点 $i$ を含む連結成分の代表元を返す
    - $i, j$ が連結 $\iff$ `root(i) == root(j)`
- `bool unite(ll i, ll j)`：頂点 $i, j$ を結ぶ辺を追加する．$i, j$ がもともと連結だったら `false` を返す
- `ll size(ll i)`：頂点 $i$ を含む連結成分の頂点数

計算量 $O(\alpha(n))$ 時間 / クエリ (ならし)
