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
 *      The idea is to match bikers to bottles using min cost matching (hungarian/mcmf), then we can assign the costs
 *      to be the distances between the biker and the bottle, and to handle the choice between bikers returning from
 *      the restaurant we can add N-1 bikers that are from the restaurant (N is the amount of bottles), the minus 1
 *      makes sure that at-least one bottle is picked up by the bikers initially.
 */

pair<int, vi> hungarian(const vector<vi> &a) {
    if (a.empty()) return {0, {}};
    int n = a.size() + 1, m = a[0].size() + 1;
    vi u(n), v(m), p(m), ans(n - 1);
    rep (i, 1, n-1) {
        p[0] = i;
        int j0 = 0;
        vi dist(m, INT_MAX), pre(m -1);
        vector<bool> done(m + 1);
        do {
            done[j0] = true;
            int i0 = p[j0], j1, delta = INT_MAX;
            rep (j, 1, m-1) if (!done[j]) {
                    auto cur = a[i0 - 1][j - 1] - u[i0] - v[j];
                    if (cur < dist[j]) dist[j] = cur, pre[j] = j0;
                    if (dist[j] < delta) delta = dist[j], j1 = j;
                }
            rep (j, 0, m-1) {
                if (done[j]) u[p[j]] += delta, v[j] -= delta;
                else dist[j] -= delta;
            }
            j0 = j1;
        } while (p[j0]);
        while (j0) {
            int j1 = pre[j0];
            p[j0] = p[j1], j0 = j1;
        }
    }
    rep (j, 1, m-1) if (p[j]) ans[p[j] - 1] = j - 1;
    return {-v[0], ans};
}

int dist(pii a, pii b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n, m;
    cin >> n >> m;
    vii a(n); // bottles
    rep (i, 0, n-1) cin >> a[i].x >> a[i].y;
    vii b(m); // couriers
    rep (i, 0, m-1) cin >> b[i].x >> b[i].y;
    pii r; // restaurant
    cin >> r.x >> r.y;
    vvi g(n, vi(m+n-1));
    rep (i, 0, n-1) {
        rep (j, 0, m-1) {
            g[i][j] = dist(b[j], a[i]) + dist(a[i], r);
        }
    }
    rep (i, 0, n-1) {
        rep (k, m, m+n-2) {
            g[i][k] = dist(r, a[i]) + dist(a[i], r);
        }
    }
    pair<int, vi> ans = hungarian(g);
    cout << ans.x;
}