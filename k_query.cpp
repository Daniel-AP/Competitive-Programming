#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct Mono {
    int v;
    static Mono zero() { return {0}; }
};

Mono operator+(Mono a, Mono b) { return {a.v+b.v}; }

struct SegTree {
    vector<Mono> s;
    int n;

    SegTree(int n) : n(n), s(2*n, Mono::zero()) {}

    void update(int pos, Mono val) {
        for (s[pos += n] = val; pos >>= 1;) s[pos] = s[pos<<1]+s[pos<<1|1];
    }

    // [l, r)
    Mono query(int l, int r) {
        Mono lv = Mono::zero(), rv = Mono::zero();
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l&1) lv = lv+s[l++];
            if (r&1) rv = s[--r]+rv;
        }
        return lv+rv;
    }
};

void solve() {

    int n; cin >> n;

    vector<pair<int, int>> a(n);

    for(int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i;
    }

    sort(all(a));

    int q; cin >> q;

    vector<array<int, 4>> qs(q);
    vector<int> ans(q);

    for(int i = 0; i < q; i++) {
        int a, b, k; cin >> a >> b >> k;
        qs[i] = {k, a, b, i};
    }

    sort(all(qs));
    reverse(all(qs));

    SegTree seg(n);

    for(int i = 0; i < q; i++) {
        while(!a.empty() && a.back().first > qs[i][0]) {
            seg.update(a.back().second, {1});
            a.pop_back();
        }
        ans[qs[i][3]] = seg.query(qs[i][1]-1, qs[i][2]).v;
    }

    for(int x: ans) cout << x << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}