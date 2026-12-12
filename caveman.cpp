#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n, m; cin >> n >> m;

    vector<vector<int>> adj(n+1);

    for(int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for(int i = 1; i <= n; i++) if(adj[i].size() == 0) return void(cout << "Brain Melt" << '\n');

    vector<bool> vis(n+1);
    queue<int> q;

    q.push(1);
    vis[1] = 1;

    while(!q.empty()) {
        int u = q.front();
        q.pop();
        for(int v: adj[u]) {
            if(!vis[v]) {
                q.push(v);
                vis[v] = 1;
            }
        }
    }

    for(int i = 2; i <= n; i++) if(!vis[i]) return void(cout << "Many" << '\n');

    for(int i = 1; i <= n; i++) if(adj[i].size() == m) return void(cout << 2 << '\n');

    cout << "Many" << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}