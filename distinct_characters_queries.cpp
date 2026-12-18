#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct Mono {
    array<bool, 26> has;
    static Mono zero() { return {}; }
};

Mono operator+(Mono a, Mono b) {
    array<bool, 26> res{};
    for(int i = 0; i < 26; i++) res[i] |= a.has[i]|b.has[i];
    return {res};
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

    string s; cin >> s;
    int n = s.length();

    SegTree seg(n);

    for(int i = 0; i < n; i++) {
        seg.s[i+seg.n] = {};
        seg.s[i+seg.n].has[s[i]-'a'] = 1;
    }

    for(int i = n-1; i >= 0; i--) {
        seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];
    }

    int q; cin >> q;

    while(q--) {
        int op; cin >> op;
        if(op == 1) {
            int pos; cin >> pos;
            char c; cin >> c;
            array<bool, 26> has{};
            has[c-'a'] = 1;
            seg.update(pos-1, {has});
        } else {
            int l, r; cin >> l >> r;
            auto has = seg.query(l-1, r).has;
            cout << count(all(has), 1) << '\n';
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