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
 * Solution I - Tomer Hambra
 * Description:
 *      This is the regular segment tree that was supposed to pass but apparently didn't.
 *      This is also the intended solution. Good job to everyone who nailed it.
 */
struct segment_tree_1{
    int l, r, m;
    segment_tree_1 *left, *right;
    int value;

    segment_tree_1(int ql, int qr): l(ql), r(qr), m((l+r)/2), left(nullptr), right(nullptr), value(1){
        if(l < r) left = new segment_tree_1(l, m), right = new segment_tree_1(m+1, r), value = left->value + right->value;
        else if(l == r) {} // clarifying there's nothing to do...
    }
    int remove(int i){ // return value int so code is nicer :))
        if(l == r) return value = 0;
        return (m < i ? right->remove(i) : left->remove(i)) , value = left->value + right->value;
    }
    int get(int k){
        if(l == r) return l;
        return k > left->value ? right->get(k - left->value) : left->get(k);
    }
};

void solve(){
    int n; cin >> n;
    vi a(n/2), b(n/2), A, B;
    for(auto &x : a) cin >> x;
    for(auto &x : b) cin >> x;

    segment_tree_1 seg(1, n);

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



