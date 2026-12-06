#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;

struct H {  // mod が 2 羃でも散らばる hash (整数用)
   size_t operator()(ll x) const { return __builtin_bswap64(x * 0x9e3779b97f4a7c15); }
};
// 高速な unordered_set / unordered_map
template<class K, class T = null_type> using HashSet = gp_hash_table<K, T, H>;
HashSet<ll, ll> a({}, {}, {}, {}, {1 << 16});  // 初期サイズは 2 羃

// 部分木サイズを持っている std::set / std::map
// s.find_by_order(k): 小さい方から k 番目 (0-indexed) の iterator. k >= size なら end()
// s.order_of_key(x): x 未満の要素数
template<class K, class T = null_type> using TreeSet =
    tree<K, T, less<K>, rb_tree_tag, tree_order_statistics_node_update>;
