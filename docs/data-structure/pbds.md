---
title: pbds (gp_hash_table / tree)
documentation_of: //src/data-structure/pbds.hpp
---

- 参考：[Policy-Based Data Structures](https://gcc.gnu.org/onlinedocs/libstdc++/manual/policy_based_data_structures.html)

GCC (libstdc++) の拡張ライブラリ．GCC 以外 (clang + libc++ など) では使えない

## 使い方

### `HashSet<K, T = null_type>`

高速な `std::unordered_set` / `std::unordered_map` (オープンアドレス法のハッシュテーブル)

- `HashSet<ll> s`：`std::unordered_set<ll>` のように使える
- `HashSet<ll, ll> m`：`std::unordered_map<ll, ll>` のように使える
- `insert` / `erase` / `find` / `operator[]` は std と同じ
    - `count` は無いので，`s.find(x) != s.end()` で判定する
- `HashSet<ll, ll> m({}, {}, {}, {}, {1 << 16})`：初期サイズを $2^{16}$ にする (2 冪にすること)．リハッシュの回数を減らせる
- ハッシュ関数 `H` は整数のキーにしか使えない．`pair` などは整数に詰めるか `H` を書き換える

計算量 期待 $O(1)$ / クエリ

### `TreeSet<K, T = null_type>`

順位を扱える `std::set` / `std::map` (部分木のサイズを持った赤黒木)

- `TreeSet<ll> s`：`std::set<ll>` のように使える
    - multiset ではない．重複を許したい場合は `pair<値, 通し番号>` を入れる
- `TreeSet<ll, ll> m`：`std::map<ll, ll>` のように使える
- `insert` / `erase` / `find` / `lower_bound` / `upper_bound` / `operator[]` は std と同じ
    - `count` は無いので，`s.find(x) != s.end()` で判定する
- `find_by_order(k)`：小さい方から $k$ 番目 (0-indexed) の要素の iterator を返す．$k \geq$ `size()` なら `end()`
- `order_of_key(x)`：$x$ 未満の要素数を返す

計算量 $O(\log n)$ / クエリ
