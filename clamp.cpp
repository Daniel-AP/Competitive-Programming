#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

const int N = 500000;

struct Mono {
    int s, cnt;
    static Mono zero() { return {0, 0}; }
};

Mono operator+(Mono a, Mono b) { return {a.s+b.s, a.cnt+b.cnt}; }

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

    int n, q; cin >> n >> q;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    SegTree seg(N+1);
    for(int i = 0; i < n; i++) seg.s[a[i]+seg.n].s += a[i], seg.s[a[i]+seg.n].cnt++;
    for(int i = N; i > 0; i--) seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];

    while(q--) {
        int op; cin >> op;
        if(op == 1) {
            int x, y; cin >> x >> y;
            x--;
            if(a[x] == y) continue;
            auto curax = seg.s[a[x]+seg.n];
            auto cury = seg.s[y+seg.n];
            curax.s -= a[x], curax.cnt--;
            cury.s += y, cury.cnt++;
            seg.update(a[x], curax);
            seg.update(y, cury);
            a[x] = y;
        } else {
            int l, r; cin >> l >> r;
            if(l > r) {
                cout << l*n << '\n';
                continue;
            }
            int lt = seg.query(0, l).cnt*l;
            int gt = seg.query(r+1, seg.n).cnt*r;
            int in = seg.query(l, r+1).s;
            cout << lt+in+gt << '\n';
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