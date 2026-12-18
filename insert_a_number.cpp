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

    vector<int> mx(n);
    mx[0] = a[0];
    for(int i = 1; i < n; i++) mx[i] = max(mx[i-1], a[i]);
    
    vector<int> pxmx(n+1);
    pxmx[1] = mx[0];
    for(int i = 2; i <= n; i++) pxmx[i] = pxmx[i-1]+mx[i-1];

    for(int i = 0; i < n; i++) {
        int cost1 = 0, cost2 = 0;
        if(x > mx[0]) {
            int j = upper_bound(mx.begin(), mx.begin()+i+1, x)-mx.begin();
            cost1 += (j+1)*x;
            cost1 += pxmx[i+1]-pxmx[j];
        }
        cost2 += pxmx[i+1];
        cost2 += mx[i];
        
        cout << max(cost1, cost2) << ' ';
    }
    cout << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}