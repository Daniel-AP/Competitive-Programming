#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n, m, l; cin >> n >> m >> l;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    multiset<int> ms;
    for(int i = 0; i < min(m, n+1); i++) ms.insert(0);

    int j = 0;

    for(int i = 0; i < l; i++) {
        if(j < n && i+1 == a[j]) {
            int x = *ms.begin();
            ms.erase(ms.begin());
            ms.insert(x+1);
            ms.erase(--ms.end());
            ms.insert(0);
            if(ms.size() > n-j) ms.erase(ms.begin());
            j++;
        } else {
            int x = *ms.begin();
            ms.erase(ms.begin());
            ms.insert(x+1);
        }
    }

    cout << *ms.rbegin() << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}