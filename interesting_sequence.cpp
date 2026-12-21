#include <bits/stdc++.h>
using namespace std;

#define int unsigned long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n, x; cin >> n >> x;

    if(n == x) return void(cout << n << '\n');

    int cur = 0;

    for(int i = 0; i < 64; i++) {
        cur += ((n>>i)&1)*(1ULL<<i);
        if((n>>i)&1) {
            if(x == (n&(n+bit_ceil(cur+1)-cur))) return void(cout << n+bit_ceil(cur+1)-cur << '\n');
        }
    }

    cout << -1 << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}