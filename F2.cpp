#include <bits/stdc++.h>
using namespace std;
#define int long long
#define sync ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define pb push_back
#define eb emplace_back
#define sz(tomer) (int)tomer.size()
#define rep(a,b,c) for(int a=(b); (a)<(c); a++)
#define per(a,b,c) for(int a=(b)-1; a>=(c); a--)
#define all(v) v.begin(), v.end()
#define x first
#define y second
#define ll long long
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef vector<pii> vii;
typedef vector<vi> vvi;
typedef vector<pair<pii,int>> viii;
template<typename T> using min_heap = priority_queue<T, vector<T>, greater<T>>;
//#pragma GCC optimize("O3,unroll-loops,inline")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
const int inf = 1e18;
const int lg = 20;

/*
 * Solution II - Tomer Hambra
 * Description:
 *      The idea is to split all the numbers to their separate bits and use a lazy segment tree on the bit flip
 *      operation. We can calculate the sum using sum queries on every bit and multiply result i by 2 ^ i. (this time
 *      not xor, but 2*...*2  i times).
 *      This solution was accepted by the original machine, and just uses less memory than @F1.cpp.
 */

struct xor_seg_tree {
    vi value, lz;
    int n;

    void pushdown(int node, int l, int r){
        int m = (l+r)/2;
        int lzn = lz[node];
        if(!lzn) return;
        lz[2*node] ^= lzn, lz[2*node + 1] ^= lzn;
        value[2*node]       = m-l+1 - value[2*node];
        value[2*node + 1]   = r-m   - value[2*node + 1];
        lz[node] = 0;
    }
    inline void pullup(int node){ value[node] = value[2*node] + value[2*node + 1]; }

    xor_seg_tree(vi& a, int b) : n(a.size()), value(4*a.size(), 0), lz(4*a.size(),0) {
        build(1, a, b, 1, n);
    }
    void build(int node, vi &a, int b, int l, int r){
        int m = (l+r)/2;
        if(l < r) {
            build(2*node, a, b, l, m);
            build(2*node +1, a, b, m+1, r);
            pullup(node);
        } else if(l == r) value[node] = !!(a[l-1] & (1 << b)); // is the b-th bit 1 in a[l-1] ?
    }
    int query(int ql, int qr) { return _query(1, ql, qr, 1, n); }
    int _query(int node, int ql, int qr, int l, int r){
        if(qr < l || r < ql) return 0;
        if(ql <= l && r <= qr) return value[node];
        pushdown(node, l, r);
        int m = (l+r)/2;
        int ret = _query(2*node, ql, qr, l, m) + _query(2*node + 1, ql, qr, m+1, r);
        return pullup(node), ret;
    }
    int bitflip(int ql, int qr){ return _bitflip(1, ql, qr, 1, n); }
    int _bitflip(int node, int ql, int qr, int l, int r){ // flips all bits in [ql, qr]  (equivalent to xor 1)
        if(qr < l || r < ql) return 0;
        if(ql <= l && r <= qr) return value[node] = r-l+1 - value[node], lz[node] ^= 1;
        int m = (l+r)/2;
        return pushdown(node, l, r), _bitflip(2*node, ql, qr, l, m),
                _bitflip(2*node + 1, ql, qr, m+1, r), pullup(node), 1;
    }
};

void solve(){
    int n, m; cin >> n;
    vi a(n); for(auto &x: a) cin >> x;
    vector<xor_seg_tree> vseg;
    rep(i, 0, 25) vseg.pb(xor_seg_tree(a, i));
    cin >> m;
    while(m--){
        int x, y, z; cin >> x >> y >> z; --x;
        if(x) {
            cin >> x;
            rep(i, 0, 25) if(x & (1 << i)) vseg[i].bitflip(y, z);
        }
        else {
            int su = 0, p = 1;
            rep(i, 0, 25) su += p * vseg[i].query(y, z), p <<= 1;
            cout << su << "\n";
        }
    }
}

int32_t main(){
    cin.tie(0)->sync_with_stdio(false), cout.tie(0);
    int t=1; //cin >> t;
    while(t--) solve();
}