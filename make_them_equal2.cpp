#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

const int N = 1000;
vector<int> ops(N+1);

void pre() {

    for(int i = 2; i <= N; i++) ops[i] = INF;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= i; j++) {
            if(i+i/j > N) continue;
            ops[i+i/j] = min(ops[i+i/j], ops[i]+1);
        }
    }

}

void solve() {

    int n, k; cin >> n >> k;

    vector<int> b(n), c(n);

    for(int i = 0; i < n; i++) cin >> b[i];
    for(int i = 0; i < n; i++) cin >> c[i];

    k = min(k, n*17);

    vector<int> dp(k+1);

    for(int i = 0; i < n; i++) {
        for(int j = k; j >= 0; j--) {
            if(j < ops[b[i]]) continue;
            dp[j] = max(dp[j], dp[j-ops[b[i]]]+c[i]);
        }
    }

    cout << dp[k] << '\n';

}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    pre();

    while(t--) solve();

    return 0;

}