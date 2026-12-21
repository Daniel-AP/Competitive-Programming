#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n; cin >> n;

    vector<int> b(n);
    for(int i = 0; i < n; i++) cin >> b[i];

    vector<vector<int>> can(n);
    for(int i = 0; i < n; i++) {
        if(i+b[i] < n) can[i+b[i]].push_back(i);
        if(i-b[i] >= 0) can[i].push_back(i-b[i]);
    }

    vector<int> dp(n+1);
    dp[0] = 1;

    for(int i = 2; i <= n; i++) {
        for(int j: can[i-1]) {
            dp[i] |= dp[j];
        }
    }

    cout << (dp[n] ? "YES" : "NO") << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}