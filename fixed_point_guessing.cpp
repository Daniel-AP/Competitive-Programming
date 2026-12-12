#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

vector<int> ask(int l, int r) {
    cout << "? " << l << ' ' << r << endl;
    vector<int> ans;
    for(int i = l; i <= r; i++) {
        int x; cin >> x;
        ans.push_back(x);
    }
    return ans;
}

void solve() {

    int n; cin >> n;
    int l = 1, r = n, mid;

    while(l < r) {
        mid = l+(r-l)/2;
        auto res = ask(l, mid);
        int cnt = 0;
        for(int x: res) if(x >= l && x <= mid) cnt++;
        if(cnt%2) r = mid;
        else l = mid+1;
    }

    auto ans = ask(l, l);
    
    cout << "! " << ans[0] << endl;
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}