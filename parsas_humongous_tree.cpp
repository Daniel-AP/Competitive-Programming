#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n; cin >> n;

    vector<int> l(n), r(n);
    for(int i = 0; i < n; i++) cin >> l[i] >> r[i];

    vector<vector<int>> adj(n);

    for(int i = 0; i < n-1; i++) {
        int u, v; cin >> u >> v;
        u--, v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<array<int, 2>> dp(n);

    auto dfs = [&](auto& self, int u, int p) -> void {
        for(int v: adj[u]) {
            if(v == p) continue;
            self(self, v, u);
            dp[u][0] += max(abs(l[u]-l[v])+dp[v][0], abs(l[u]-r[v])+dp[v][1]);
            dp[u][1] += max(abs(r[u]-l[v])+dp[v][0], abs(r[u]-r[v])+dp[v][1]);
        }
    };

    dfs(dfs, 0, -1);

    cout << max(dp[0][0], dp[0][1]) << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}