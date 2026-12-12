#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct Mono {
    int mx, mx2, cnt, cnt2;
    static Mono zero() { return {-INF, -INF, 0, 0}; }
};

Mono operator+(Mono a, Mono b) {
    if(a.mx < b.mx) swap(a, b);
    if(a.mx != b.mx) {
        if(a.mx2 > b.mx) return {a.mx, a.mx2, a.cnt, a.cnt2};
        if(a.mx2 < b.mx) return {a.mx, b.mx, a.cnt, b.cnt};
        return {a.mx, a.mx2, a.cnt, a.cnt2+b.cnt};
    } else {
        if(a.mx2 > b.mx2) return {a.mx, a.mx2, a.cnt+b.cnt, a.cnt2};
        if(a.mx2 < b.mx2) return {a.mx, b.mx2, a.cnt+b.cnt, b.cnt2};
        return {a.mx, a.mx2, a.cnt+b.cnt, a.cnt2+b.cnt2};
    }
}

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

    int n, q; cin >> n >> q;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    SegTree seg(n);

    for(int i = 0; i < n; i++) seg.s[i+seg.n] = {a[i], -INF, 1, 0};
    for(int i = n-1; i >= 1; i--) seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];

    while(q--) {
        int op; cin >> op;
        if(op == 1) {
            int p, x; cin >> p >> x;
            seg.update(p-1, {x, -INF, 1, 0});
        } else {
            int l, r; cin >> l >> r;
            cout << seg.query(l-1, r).cnt2 << '\n';
        }
    }

}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}