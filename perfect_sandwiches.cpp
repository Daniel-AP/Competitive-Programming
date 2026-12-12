#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int a, b; cin >> a >> b;
    int ans = 0;

    while(a-2 > b-1 && a > 1 && b > 0) {
        ans++;
        a -= 2;
        b--;
    }

    if(a > b && a > 1 && b > 0) ans++;

    cout << (ans == 0 ? -1 : ans) << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}