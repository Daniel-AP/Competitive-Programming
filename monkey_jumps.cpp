#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n, m, s; cin >> n >> m >> s;

    vector<int> h(n+1);
    for(int i = 1; i <= n; i++) cin >> h[i];

    vector<vector<pair<int, int>>> adj(n+1);

    for(int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back({ h[v], v });
        adj[v].push_back({ h[u], u });
    }

    for(int i = 1; i <= n; i++) {
        sort(all(adj[i]));
        reverse(all(adj[i]));
    }

    vector<bool> vis(n+1);
    vector<int> dist(n+1, -1);
    vector<int> lst(n+1);
    queue<int> q;

    for(int i = 1; i <= n; i++) {
        lst[i] = adj[i].size()-1;
    }

    q.push(s);
    vis[s] = true;
    dist[s] = 0;

    while(!q.empty()) {
        int u = q.front();
        q.pop();
        vector<int> neighs;
        for(auto [hv, v]: adj[u]) {
            int d = h[u]-hv;
            if(d < 0) continue;
            neighs.push_back(v);
            while(lst[v] >= 0 && adj[v][lst[v]].first <= h[u]+d) {
                neighs.push_back(adj[v][lst[v]].second);
                lst[v]--;
            }
        }
        for(int k: neighs) {
            if(vis[k]) continue;
            vis[k] = true;
            dist[k] = dist[u]+1;
            q.push(k);
        }
    }

    for(int i = 1; i <= n; i++) cout << dist[i] << ' ';
    cout << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}