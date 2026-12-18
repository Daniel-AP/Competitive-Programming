#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct Mono {
    int mn, cnt, g;
    static Mono zero() { return {INF, 0, 0}; }
};

Mono operator+(Mono a, Mono b) {
    int mn = min(a.mn, b.mn);
    int cnt = (a.mn == b.mn ? a.cnt+b.cnt : (a.mn < b.mn ? a.cnt : b.cnt));
    int g = gcd(a.g, b.g);
    return {mn, cnt, g};
}

struct SegTree {
    int n;
    vector<Mono> s;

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

    vector<int> s(n);
    for(int i = 0; i < n; i++) cin >> s[i];

    SegTree seg(n);
    
    for(int i = 0; i < n; i++) {
        seg.s[i+seg.n] = {s[i], 1, s[i]};
    }

    for(int i = n-1; i > 0; i--) {
        seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];
    }

    int q; cin >> q;

    while(q--) {
        int l, r; cin >> l >> r;
        l--;
        auto [mn, cnt, g] = seg.query(l, r);
        int ans = (mn == g ? r-l-cnt : r-l);
        cout << ans << '\n';
    }
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}