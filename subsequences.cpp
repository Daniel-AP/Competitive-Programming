#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

const int K = 11;

struct Mono {
    array<int, K+1> v;
    static Mono zero() { return {}; }
};

Mono operator+(Mono a, Mono b) {
    array<int, K+1> v;
    for(int i = 0; i <= K; i++) v[i] = a.v[i]+b.v[i];
    return {v};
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

    int n, k; cin >> n >> k;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    SegTree seg(n);

    for(int i = 0; i < n; i++) {
        int x = a[i]-1;
        auto cur = seg.query(0, x).v;
        auto v = seg.s[x+seg.n].v;
        v[1]++;
        for(int kk = 2; kk <= K; kk++) {
            v[kk] += cur[kk-1];
        }
        seg.update(x, {v});
    }

    cout << seg.s[1].v[k+1] << '\n';

}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}