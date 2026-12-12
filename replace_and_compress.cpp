#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    string s; cin >> s;
    int n = s.length();
    int ans = 1;

    int cur = 1;
    vector<int> segs;

    for(int i = 1; i < n; i++) {
        if(s[i-1] == s[i]) cur++;
        else {
            ans = max(ans, 1LL+(cur>=3));
            segs.push_back(cur);
            cur = 1;
        }
    }

    ans = max(ans, 1LL+(cur>=3));
    segs.push_back(cur);

    for(int i = 1; i+1 < segs.size(); i++) {
        if(segs[i] == 1) {
            ans++;
            break;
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