#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n; cin >> n;

    vector<pair<int, int>> ab(n);
    for(int i = 0; i < n; i++) {
        cin >> ab[i].first >> ab[i].second;
    }

    vector<int> cnt(n+1);
    for(int i = 0; i < n; i++) {
        if(ab[i].first == ab[i].second) return void(cout << "NO" << '\n');
        cnt[ab[i].first]++;
        cnt[ab[i].second]++;
    }

    for(int i = 1; i <= n; i++) if(cnt[i] != 2) return void(cout << "NO" << '\n');
    
    vector<vector<int>> cont(n+1);
    for(int i = 0; i < n; i++) {
        cont[ab[i].first].push_back(i);
        cont[ab[i].second].push_back(i);
    }

    vector<vector<int>> adj(n);

    for(int i = 1; i <= n; i++) {
        for(int j = 0; j < cont[i].size(); j++) {
            for(int k = j+1; k < cont[i].size(); k++) {
                if(cont[i][j] == cont[i][k]) continue;
                if(find(all(adj[cont[i][j]]), cont[i][k]) != adj[cont[i][j]].end() || find(all(adj[cont[i][k]]), cont[i][j]) != adj[cont[i][k]].end()) continue;
                adj[cont[i][j]].push_back(cont[i][k]);
                adj[cont[i][k]].push_back(cont[i][j]);
            }
        }
    }
    
    queue<int> q;
    vector<int> color(n, -1);

    for(int i = 0; i < n; i++) {
        if(color[i] != -1) continue;
        q.push(i);
        color[i] = 0;
        while(!q.empty()) {
            int u = q.front(); q.pop();
            for(int v: adj[u]) {
                if(color[v] != -1) {
                    if(color[v] == color[u]) return void(cout << "NO" << '\n');
                } else {
                    q.push(v);
                    color[v] = 1-color[u];
                }
            }
        }
    }

    cout << "YES" << '\n';

}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}