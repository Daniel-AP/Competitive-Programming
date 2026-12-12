#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int n, m; cin >> n >> m;
    string s; cin >> s;

    vector<vector<array<int, 3>>> px(n+1, vector<array<int, 3>>(3));

    px[0] = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };

    for(int i = 1; i <= n; i++) {
        px[i] = px[i-1];
        char ch = s[i-1];
        px[i][ch-'a'][(i-1)%3]++;
    }

    while(m--) {

        int l, r; cin >> l >> r;

        auto cur = px[r];
        for(int i = 0; i < 3; i++) for(int j = 0; j < 3; j++) cur[i][j] -= px[l-1][i][j];

        vector<int> perm = {0, 1, 2};
        int mn = INF;

        do {

            int cand = 0;
            cand += cur[perm[0]][1]+cur[perm[0]][2];
            cand += cur[perm[1]][0]+cur[perm[1]][2];
            cand += cur[perm[2]][0]+cur[perm[2]][1];

            mn = min(mn, cand);

        } while(next_permutation(all(perm)));

        cout << mn << '\n';

    }
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}