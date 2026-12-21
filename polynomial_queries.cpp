#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct Lazy {
    int v, cnt;
    bool neu;
    static Lazy zero() { return {0, 0, true}; }
    bool is_zero() { return neu; }
};
struct Mono {
    int s1, s2, si;
    static Mono zero() { return {0, 0, 0}; }
    void apply_lazy(Lazy d, int l, int r) { s1 += (r-l)*d.v, s2 += si*d.cnt; }
};
Lazy operator+ (Lazy a, Lazy b) { return {a.v+b.v, a.cnt+b.cnt}; }
Mono operator+ (Mono a, Mono b) { return {a.s1+b.s1, a.s2+b.s2, a.si+b.si}; }
struct SegTreeLazy {
    int len;
    vector<Mono> data;
    vector<Lazy> lazy;
    SegTreeLazy(int n) {
        len = bit_ceil(unsigned(n));
        data.assign(2*len, Mono::zero());
        lazy.assign(2*len, Lazy::zero());
    };
    SegTreeLazy(int n, vector<Mono> &a) {
        len = bit_ceil(unsigned(n));
        data.assign(2*len, Mono::zero());
        lazy.assign(2*len, Lazy::zero());
        for (int i = 0; i < n; ++i) data[i+len] = a[i];
        for (int i = len-1; i >= 1; --i) data[i] = data[i<<1]+data[i<<1|1];
    }
    int ql, qr;
    void update(int l, int r, Lazy x) {
        ql = l, qr = r;
        update(1, 0, len, x);
    }
    Mono query(int l, int r) {
        ql = l, qr = r;
        return query(1, 0, len);
    }
    void push(int i, int l, int r) {
        if (lazy[i].is_zero()) return;
        if (i < len) {
            lazy[i<<1] = lazy[i<<1]+lazy[i];
            lazy[i<<1|1] = lazy[i<<1|1]+lazy[i];
        }
        data[i].apply_lazy(lazy[i], l, r);
        lazy[i] = Lazy::zero();
    }
    Mono query(int i, int l, int r) {
        if (r <= ql || qr <= l) return Mono::zero();
        push(i, l, r);
        if (ql <= l && r <= qr) return data[i];
        int m = (l+r)>>1;
        return query(i<<1, l, m)+query(i<<1|1, m, r);
    }
    void update(int i, int l, int r, Lazy x) {
        if (l == r) return;
        push(i, l, r);
        if (r <= ql || qr <= l) return;
        if (ql <= l && r <= qr) {
            lazy[i] = lazy[i]+x;
            push(i, l, r);
            return;
        }
        int m = l+((r-l)>>1);
        update(i<<1, l, m, x); update(i<<1|1, m, r, x);
        data[i] = data[i<<1]+data[i<<1|1];
    }
};

void solve() {

    int n, q; cin >> n >> q;

    vector<Mono> a(n);

    for(int i = 0; i < n; i++) {
        int x; cin >> x;
        a[i].s2 = x;
        a[i].si = i+1;
    }

    SegTreeLazy seg(n, a);

    while(q--) {
        int op; cin >> op;
        int a, b; cin >> a >> b;
        a--;
        if(op == 1) {
            seg.update(a, b, {a, 1, false});
        } else {
            auto res = seg.query(a, b);
            cout << res.s2-res.s1 << '\n';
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