#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
#define MOD 998244353

void solve() {

    int n; cin >> n;

    vector<int> a(n+1);
    for(int i = 1; i <= n; i++) cin >> a[i];

    vector<array<int, 2>> dp(n+1, {0, 0});
    dp[0][0] = 1;

    if(a[1] == 0) dp[1][0] = 1;
    dp[1][1] = 1;

    for(int i = 2; i <= n; i++) {
        if(a[i-1] == a[i]) dp[i][0] += dp[i-1][0], dp[i][0] %= MOD;
        if(i-2 >= 0 && a[i-2] == a[i]-1) dp[i][0] += dp[i-2][0], dp[i][0] %= MOD;
        dp[i][1] += dp[i-1][0], dp[i][1] %= MOD;
    }

    cout << (dp[n][0]+dp[n][1])%MOD << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}