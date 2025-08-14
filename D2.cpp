#include <bits/stdc++.h>
using namespace std;
#define sync ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define pb push_back
#define eb emplace_back
#define sz(tomer) tomer.size()
#define rep(a,b,c) for(int a=(b); (a)<(c); a++)
#define per(a,b,c) for(int a=(b)-1; a>=(c); a--)
#define all(v) v.begin(), v.end()
#define x first
#define y second
#define int long long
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
 *      This is the intended solution of the judge (one that passes the tests).
 *      The idea is to store only the value in the segment tree, and use index 1 as root, and 2*i, 2*i+1 as the children
 *      of i.
 *      Some contestants also used Fenwick Tree, but it was not needed.
 */
struct segment_tree_2{
    int n;
    vi value;
    segment_tree_2(int n): value(2*n, 1){
        build(1, 1, n);
    }

    void build(int node, int l, int r){
        if(l == r) return;
        int m = (l+r) / 2;
        build(2*node, l, m), build(2*node + 1, m+1, r);
        value[node] = value[2*node] + value[2*node + 1];
    }

    inline void remove(int i) { _remove(1, i, 1, n); }
    void _remove(int node, int i, int l, int r){ // return value int so code is nicer :))
        if(l == r) {
            value[node] = 0;
            return;
        } int m = (l+r) / 2;
        if(m < i) _remove(2*node + 1, i, l, m);
        else _remove(2*node, i, m+1, r);
        value[node] = value[2*node] + value[2*node + 1];
    }

    inline int get(int k){ return _get(1, k, 1, n); }
    int _get(int node, int k, int l, int r){
        if(l == r) return l;
        return k > value[2*node]
                ? _get(2*node + 1, k - value[2*node], 1, n)
                : _get(2*node, k, 1, n);
    }
};

void solve(){
    int n; cin >> n;
    vi a(n/2), b(n/2), A, B;
    for(auto &x : a) cin >> x;
    for(auto &x : b) cin >> x;

    segment_tree_2 seg(n);

    int idx;
    rep(i, 0, n/2){
        idx = seg.get(a[i]);
        A.pb(idx), seg.remove(idx);
        idx = seg.get(b[i]);
        B.pb(idx), seg.remove(idx);
    }

    for(auto &x : A) cout << x << " ";
    cout << "\n";
    for(auto &x : B) cout << x << " ";
    cout << "\n";
}

signed main(){sync
    int t=1; // cin >> t;
    while(t--) solve();
}



