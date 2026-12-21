#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct Mono {
    int s, mx;
    static Mono zero() { return {0, 0}; }
};

Mono operator+(Mono a, Mono b) { return {a.s+b.s, max(a.mx, b.mx)}; }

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

    int find(int l, int r, int k) {

        int ans = INF;

        auto subfind = [&](int x) -> int {
            if(s[x].mx < k) return INF;
            while(x < n) {
                if(s[x<<1].mx >= k) x = x<<1;
                else x = x<<1|1;
            }
            return x-n;
        };

        for(l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if(l&1) ans = min(ans, subfind(l++));
            if(r&1) ans = min(ans, subfind(--r));
        }

        return ans;
        
    }

};


void solve() {

    int n, m; cin >> n >> m;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    SegTree seg(n);
    for(int i = 0; i < n; i++) seg.s[i+seg.n] = {a[i], a[i]};
    for(int i = n-1; i > 0; i--) seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];

    while(m--) {
        int op; cin >> op;
        if(op == 1) {
            int l, r; cin >> l >> r;
            l--;
            cout << seg.query(l, r).s << '\n';
        } else if(op == 2) {
            int l, r, x; cin >> l >> r >> x;
            l--;
            int f = seg.find(l, r, x);
            while(f != INF) {
                seg.update(f, {a[f]%x, a[f]%x});
                a[f] %= x;
                f = seg.find(l, r, x);
            }
        } else {
            int k, x; cin >> k >> x;
            k--;
            seg.update(k, {x, x});
            a[k] = x;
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