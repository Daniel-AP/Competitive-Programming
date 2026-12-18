#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n; cin >> n;
    string s; cin >> s;

    int cur = 1, ans = 0;

    for(int i = 1; i < n+1; i++) {
        if(s[i] == s[i-1]) {
            cur++;
        } else {
            ans += (cur>1);
            cur = 1;
        }
    }

    ans += (cur>1);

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