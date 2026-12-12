#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n, k; cin >> n >> k;
    string s; cin >> s;

    vector<string> cands;

    while(!s.empty()) {
        string t = s;
        while(t.size() < k) t += s;
        t = t.substr(0, k);
        cands.push_back(t);
        s.pop_back();
    }

    cout << *min_element(all(cands)) << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}