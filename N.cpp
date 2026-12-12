#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n; cin >> n;

    vector<string> ss(n);
    for(int i = 0; i < n; i++) cin >> ss[i];

    int p = 0;
    string s = ss[0];

    vector<bool> m(n, true);
    int ans = 0;
    bool con = false, tab = false;

    while(p < s.length()) {
        con = false;
        for(int i = 1; i < n; i++) {
            if(!m[i]) continue;
            if(p >= ss[i].length() || ss[i][p] != s[p]) {
                ans++;
                for(int j = i; j < n; j++) {
                    if(p >= ss[j].length() || ss[j][p] != s[p]) m[j] = false;
                }
                con = true;
                break;
            }
        }
        if(con) tab = false;
        else if(!tab) ans++, tab = true;
        p++;
    }

    cout << ans << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}