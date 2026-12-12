#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n; cin >> n;

    vector<pair<int, int>> a(n);
    for(int i = 0; i < n; i++) cin >> a[i].first >> a[i].second;

    int lb = 2, rb = n, mid, ans = 1;

    while(lb <= rb) {
        mid = lb+(rb-lb)/2;
        int j = 0;
        for(int i = 0; i < n; i++) {
            int lavail = min(a[i].second, mid-1), ravail = max(mid-a[i].first-1, 0LL);
            if(lavail < ravail) continue;
            if(j < ravail || j > lavail) continue;
            j++;
        }
        if(j == mid) {
            ans = mid;
            lb = mid+1;
        } else {
            rb = mid-1;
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