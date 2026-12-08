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

計算量 期待 $O(1)$ 時間 / クエリ

#### 注意点

- `bucket_size` をかならず 2 冪にするため，`i := hash(x) % bucket_size` はビット演算で高速に計算できます．
- insert では，まず `bucket[i]` を試し，埋まっていれば `bucket[i+1]` を試し，… を繰り返します．したがって，**`hash(x) % bucket_size` の値が連続していると，計算量が悪化します．**

### `TreeSet<K, T = null_type>`

順位を扱える `std::set` / `std::map` (部分木のサイズを持った赤黒木)

- `TreeSet<ll> s`：`std::set<ll>` のように使える
    - multiset ではない．重複を許したい場合は `pair<値, 通し番号>` を入れる
- `TreeSet<ll, ll> m`：`std::map<ll, ll>` のように使える
- `insert` / `erase` / `find` / `lower_bound` / `upper_bound` / `operator[]` は std と同じ
    - `count` は無いので，`s.find(x) != s.end()` で判定する
- `find_by_order(k)`：小さい方から $k$ 番目 (0-indexed) の要素の iterator を返す．$k \geq$ `size()` なら `end()`
- `order_of_key(x)`：$x$ 未満の要素数を返す

計算量 $O(\log n)$ 時間 / クエリ
