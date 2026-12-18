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

    int n, q; cin >> n >> q;
    string s; cin >> s;

    SegTree seg(n-1);
    for(int i = 0; i+1 < n; i++) seg.s[i+seg.n] = {(s[i]==s[i+1])};
    for(int i = seg.n-1; i > 0; i--) seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];

    while(q--) {
        int op, l, r; cin >> op >> l >> r;
        l--, r--;
        if(op == 1) {
            if(l > 0) seg.update(l-1, {1-seg.s[l-1+seg.n].v});
            if(r < seg.n) seg.update(r, {1-seg.s[r+seg.n].v});
        } else {
            cout << (seg.query(l, r).v == 0 ? "Yes" : "No") << '\n';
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