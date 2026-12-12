#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n, x; cin >> n >> x;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    vector<int> dp(n, INF);
    dp[0] = a[0];

    string ans = "-";

    for(int i = 1; i < n; i++) {
        vector<array<int, 2>> b = {{a[i], '-'}, {a[i]+x, '+'}, {a[i]*x, '*'}};
        sort(all(b));
        if(b.back()[0] < dp[i-1]) return void(cout << -1 << '\n');
        for(int j = 0; j < 3; j++) {
            if(b[j][0] >= dp[i-1]) {
                ans += b[j][1];
                dp[i] = b[j][0];
                break;
            }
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