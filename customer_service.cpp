#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n; cin >> n;

    vector<vector<int>> a(n, vector<int>(n));

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) cin >> a[i][j];
    }

    vector<int> has;
    int ans = 0, prev = -1;

    for(int i = 0; i < n; i++) {
        int cnt = 0;
        while(n-cnt-1 >= 0 && a[i][n-cnt-1] == 1) cnt++;
        has.push_back(cnt);
    }

    sort(all(has));

    for(int i = 0; i < has.size(); i++) {
        if(has[i] > prev) ans++, prev++;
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