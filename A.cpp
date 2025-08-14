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
 * Solution - Tomer Hambra
 * Description:
 *      The idea is that anyone loses to the maxima, so you always can leave max and a[j] unless k=1, and then
 *      it is possible if a[j] is the maximum value.
 */
void solve(){
    int n, k, j, mx=-inf; cin >> n >> j >> k;
    vi a(n); for(auto &x : a) cin >> x, mx = max(mx, x);
    int jth = a[j-1];
    if(k == 1) cout << (jth == mx ? "yEs\n" : "nO\n");
    else cout << "yEs\n";
}
int32_t main(){
    cin.tie(0)->sync_with_stdio(false), cout.tie(0);
    int t=1; cin >> t;
    while(t--) solve();
}