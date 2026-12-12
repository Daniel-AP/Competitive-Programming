#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n, m; cin >> n >> m;

    vector<vector<int>> mat(n, vector<int>(m));

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            cin >> mat[i][j];
        }
    }

    int cnt1 = 0;
    for(int i = 0; i < n; i++) for(int j = 0; j < m; j++) cnt1 += (mat[i][j]==1);

    vector<int> colcnt(m);

    for(int j = 0; j < m; j++) {
        for(int i = 0; i < n; i++) {
            colcnt[j] += (mat[i][j]==1);            
        }
    }

    int tot = 0;
    for(int j = 0; j < m; j++) tot += colcnt[j];

    int cur = 0, j = 0;
    string ans;

    for(; j < m; j++) {
        if(cur+colcnt[j] > tot/2) break;
        ans += "R";
        cur += colcnt[j];
    }

    int down = 0;

    if(cur < tot/2) {
        int i = n-1;

        for(; i >= 0; i--) {
            if(cur == tot/2) {i++; break;}
            cur += (mat[i][j]==1);
            if(cur == tot/2) {break;}
        }

        ans += string(i, 'D');
        ans += "R";
        down += i;
    }

    while(down < n) ans += "D", down++;
    while(ans.size() < n+m) ans += "R";

    cout << cur*(tot-cur) << '\n';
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