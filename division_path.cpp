#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n; cin >> n;

    vector<array<int, 2>> a(n);
    for(int i = 0; i < n; i++) cin >> a[i][0] >> a[i][1];

    int mxi = 0, mxj = 0;
    for(int i = 0; i < n; i++) mxi = max(mxi, a[i][0]), mxj = max(mxj, a[i][1]);

    vector<vector<int>> cnt(mxi+1, vector<int>(mxj+1));

    for(int i = 0; i < n; i++) {
        cnt[a[i][0]][a[i][1]]++;
    }

    vector<vector<int>> dp(mxi+1, vector<int>(mxj+1));

    for(int i = 0; i <= mxi; i++) {
        int mx = 0;
        for(int j = 0; j <= mxj; j++) {
            int cand = mx;
            if(i-1 >= 0) cand = max(cand, dp[i-1][j]);
            dp[i][j] = cand+cnt[i][j];
            mx = max(mx, dp[i][j]);
        }
    }

    int ans = 0;
    
    for(int i = 0; i <= mxi; i++) {
        for(int j = 0; j <= mxj; j++) {
            ans = max(ans, dp[i][j]);
        }
    }

    cout << ans << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}