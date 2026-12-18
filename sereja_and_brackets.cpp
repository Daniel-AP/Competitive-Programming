#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct Mono {
    int len, op, clo;
    static Mono zero() { return {0, 0, 0}; }
};

Mono operator+(Mono a, Mono b) {
    int len = a.len+b.len+min(a.op, b.clo)*2;
    int op = a.op+b.op-min(a.op, b.clo);
    int clo = a.clo+b.clo-min(a.op, b.clo);
    return {len, op, clo};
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

    string s; cin >> s;
    int n = s.length();

    int m; cin >> m;

    SegTree seg(n);

    for(int i = 0; i < n; i++) {
        if(s[i] == '(') {
            seg.s[i+seg.n] = {0, 1, 0};
        } else {
            seg.s[i+seg.n] = {0, 0, 1};
        }
    }

    for(int i = n-1; i > 0; i--) {
        seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];
    }

    while(m--) {
        int l, r; cin >> l >> r;
        l--;
        cout << seg.query(l, r).len << '\n';
    }
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}