#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

#define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n, k; cin >> n >> k;

    vector<vector<array<int, 2>>> dp(n+2, vector<array<int, 2>>(k+1));

    for(int j = 1; j <= k; j++) {
        for(int i = n; i >= 1; i--) {
            dp[i][j][0] = (j>1)+(j>1)*dp[i-1][j-1][1]+dp[i+1][j][0];
            dp[i][j][0] %= MOD;
        }
        for(int i = 1; i <= n; i++) {
            dp[i][j][1] = (j>1)+(j>1)*dp[i+1][j-1][0]+dp[i-1][j][1];
            dp[i][j][1] %= MOD;
        }
    }

    cout << dp[1][k][0]+1 << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}