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
 * Solution I - Tomer Hambra
 * Description:
 *      The idea is to split all the numbers to their separate bits and use a lazy segment tree on the bit flip
 *      operation. We can calculate the sum using sum queries on every bit and multiply result i by 2 ^ i. (this time
 *      not xor, but 2*...*2  i times).
 *      This solution is again not accepted due to Memory Limit Exceeded (MLE), and that shouldn't have been the case,
 *      and should be fixed now.
 */




struct xor_seg_tree {
    int l, r, m;
    xor_seg_tree * left, * right;
    int value, lz;

    int length(){ return r-l+1; }
    void pushdown(){
        if(!lz) return;
        left->lz ^= lz, right->lz ^= lz;
        left->value  = left->length()  - left->value;
        right->value = right->length() - right->value;
        lz = 0;
    }
    inline void pullup(){ value = left->value + right->value; }

    xor_seg_tree(int ql, int qr, vi& a, int b) : l(ql), r(qr), m((l+r)/2), left(nullptr), right(nullptr), value(0), lz(0) {
        if(l < r) left = new xor_seg_tree(l, m, a, b), right = new xor_seg_tree(m+1, r, a, b), pullup();
        else if(l == r) value = !!(a[l-1] & (1 << b)); // is the b-th bit 1 in a[l-1] ?
    }
    int query(int ql, int qr){
        if(qr < l || r < ql) return 0;
        if(ql <= l && r <= qr) return value;
        pushdown();
        int ret = left->query(ql, qr) + right->query(ql, qr);
        return pullup(), ret;
    }
    int bitflip(int ql, int qr){ // flips all bits in [ql, qr]  (equivalent to xor 1)
        if(qr < l || r < ql) return 0;
        if(ql <= l && r <= qr) return value = length() - value, lz ^= 1;
        return pushdown(), left->bitflip(ql, qr), right->bitflip(ql, qr), pullup(), 1;
    }
};

void solve(){
    int n, m; cin >> n;
    vi a(n); for(auto &x: a) cin >> x;
    vector<xor_seg_tree> vseg;
    rep(i, 0, 25) vseg.pb(xor_seg_tree(1, n, a, i));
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