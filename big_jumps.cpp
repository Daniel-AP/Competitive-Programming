#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n; cin >> n;
    string s; cin >> s;

    int cntX = 0, cntY = 0, ans = 0;
    char lastX = '?', lastY = '?';

    for(char move: s) {
        if(move == 'L' || move == 'R') {
            if(lastX != move) ans += cntX;
            lastX = move;
            cntX++;
            cntY = 0;
        } else {
            if(lastY != move) ans += cntY;
            lastY = move;
            cntY++;
            cntX = 0;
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