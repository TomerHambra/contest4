#include <bits/stdc++.h>
using namespace std;
#define sync ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define pb push_back
#define eb emplace_back
#define sz(tomer) tomer.size()
#define rep(a,b,c) for(int a=(b); (a)<(c); a++)
#define per(a,b,c) for(int a=b-1; a>=c; a--)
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
const int md = 1e9+7;
/*
 * Solution - Yarin Saraga
 * Description:
 *      This is Yarin's solution. His idea was to realize there exists a sequence that achieves 6 planks using 7,
 *      and then using it until we can't, and then there are only a few cases to handle.
 */
void solve(){
    int n, counter = 0;
    cin >> n;
    while(n > 5){
        counter += 7;
        n -= 6;
        // can make this into a calculation in O(1), but dont need to and more trivial this way
    }
    if(n == 0) cout << counter << '\n';
    else cout << counter + n + 1 << '\n';
}
signed main() {sync
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}