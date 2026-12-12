#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

const int N = 1000005;

void print(__int128_t x) {
    if(x == 0) {
        cout << '0';
        return;
    }
    if(x < 0) {
        cout << '-';
        x = -x;
    }
    string s;
    while(x > 0) {
        s.push_back(char('0'+x%10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}

void solve() {

    int n; cin >> n;

    vector<multiset<int>> a(N);
    vector<__int128_t> dp(N);

    multiset<__int128_t> ans;

    for(int i = 0; i < n; i++) {
        int t, d, b; cin >> t >> d >> b;
        if(t == 1) {
            a[d].insert(b);
            if(ans.contains(dp[d])) ans.erase(ans.find(dp[d]));
            dp[d] = max(dp[d], (__int128_t)b);
            if(2*d < N) dp[d] = max(dp[d], __int128_t(b)+dp[2*d]);
            if(2*d+1 < N) dp[d] = max(dp[d], __int128_t(b)+dp[2*d+1]);
            ans.insert(dp[d]);
            int cur = d/2;
            while(cur > 0) {
                if(ans.contains(dp[cur])) ans.erase(ans.find(dp[cur]));
                if(a[cur].empty()) {
                    dp[cur] = 0;
                    ans.insert(dp[cur]);
                    cur /= 2;
                    continue;
                }
                __int128_t mx = *a[cur].rbegin();
                dp[cur] = max({ dp[cur], mx+dp[2*cur] });
                if(2*cur+1 < N) dp[cur] = max(dp[cur], mx+dp[2*cur+1]);
                ans.insert(dp[cur]);
                cur /= 2;
            }
        } else {
            a[d].erase(a[d].find(b));
            if(ans.contains(dp[d])) ans.erase(ans.find(dp[d]));
            __int128_t mx = (a[d].empty() ? 0 : *a[d].rbegin());
            dp[d] = max(__int128_t(0), mx);
            if(!a[d].empty()) {
                if(2*d < N) dp[d] = max(dp[d], mx+dp[2*d]);
                if(2*d+1 < N) dp[d] = max(dp[d], mx+dp[2*d+1]);
            }
            ans.insert(dp[d]);
            int cur = d/2;
            while(cur > 0) {
                if(ans.contains(dp[cur])) ans.erase(ans.find(dp[cur]));
                if(a[cur].empty()) {
                    dp[cur] = 0;
                    ans.insert(dp[cur]);
                    cur /= 2;
                    continue;
                }
                __int128_t mx = *a[cur].rbegin();
                dp[cur] = max(mx+dp[2*cur], __int128_t(0));
                if(2*cur+1 < N) dp[cur] = max(dp[cur], mx+dp[2*cur+1]);
                ans.insert(dp[cur]);
                cur /= 2;
            }
        }
        if(ans.empty()) cout << 0;
        else print(*ans.rbegin());
        cout << '\n';
    }
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}