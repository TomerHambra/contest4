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
 * Solution - Tomer Hambra
 * Description:
 *      The idea is to notice that if we need to use some name tag it is equivalent to just pick the flag itself.
 *      Therefore, the problem reduces to minimum vertex cover in the bipartite graph of X = colors, Y = flags.
 *      Konig's Theorem states that the minimum vertex cover in bipartite graph is equal to maximum matching, so
 *      we use dinic's flow algorithm to get the maximum matching.
 *
 *      In short:   problem E -----> minimum bipartite vertex cover -----> maximum bipartite matching -----> max flow
 */


struct Dinic {
    struct Edge {
        int to, rev;
        ll c, oc;
        ll flow() { return max(oc - c, 0LL); } // if you need flows
    };
    vi lvl, ptr, q;
    vector<vector<Edge>> adj;
    Dinic(int n): lvl(n), ptr(n), q(n), adj(n) {}
    void addEdge(int a, int b, ll c, ll rcap = 0) {
        adj[a].push_back({b, sz(adj[b]), c, c});
        adj[b].push_back({a, sz(adj[a]) - 1, rcap, rcap});
    }
    ll dfs(int v, int t, ll f) {
        if (v == t || !f) return f;
        for (int& i = ptr[v]; i < sz(adj[v]); i++) {
            Edge& e = adj[v][i];
            if (lvl[e.to] == lvl[v] + 1)
                if (ll p = dfs(e.to, t, min(f, e.c))) {
                    e.c -= p, adj[e.to][e.rev].c += p;
                    return p;
                }
        }
        return 0;
    }
    ll calc(int s, int t) {
        ll flow = 0;
        q[0] = s;
        rep(L, 0, 31) do { // 'int L=30' maybe faster for random data
                lvl = ptr = vi(sz(q));
                int qi = 0, qe = lvl[s] = 1;
                while (qi < qe && !lvl[t]) {
                    int v = q[qi++];
                    for (Edge e : adj[v])
                        if (!lvl[e.to] && e.c >> (30 - L))
                            q[qe++] = e.to, lvl[e.to] = lvl[v] + 1;
                }
                while (ll p = dfs(s, t, LLONG_MAX)) flow += p;
            }
            while (lvl[t]) ;
        return flow;
    }
    bool leftOfMinCut(int a) { return lvl[a] != 0; }
};
void solve(){
    int f, c; cin >> f >> c;
    Dinic d(f+c + f + 2);
    rep(i, 0, f){
        int ci; cin >> ci;
        d.addEdge(f+c+i, f+c+f+1, 1);
        rep(j, 0, ci){
            int k; cin >>k;
            d.addEdge(f+k-1, f+c+i, 1);
        }
    }
    rep(i, 0, f+c) d.addEdge(f+c+f, i, 1);
    cout << d.calc(f+c+f, f+c+f+1);
}
int32_t main(){
    cin.tie(0)->sync_with_stdio(false), cout.tie(0);
    int t=1; //cin >> t;
    while(t--) solve();
}