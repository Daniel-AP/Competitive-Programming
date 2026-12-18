#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct Mono {
    int v;
    static Mono zero() { return {0}; }
};

Mono operator+(Mono a, Mono b) {
    return {a.v+b.v};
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

    int n, m; cin >> n >> m;

    vector<int> p(n), ind(n+1);
    for(int i = 0; i < n; i++) {
        cin >> p[i];
        ind[p[i]] = i;
    }

    vector<vector<int>> divinds(n);

    for(int i = 1; i <= n; i++) {
        for(int j = i; j <= n; j += i) {
            divinds[min(ind[i], ind[j])].push_back(max(ind[i], ind[j]));
        }
    }

    vector<array<int,3>> queries(m);
    vector<int> ans(m), cnt(n);

    for(int i = 0; i < m; i++) {
        int l, r; cin >> l >> r;
        l--;
        queries[i] = {l, r, i};
    }

    sort(queries.rbegin(), queries.rend());

    SegTree seg(n);

    int pos = n-1;

    for(auto [l, r, id]: queries) {

        while(pos >= l) {
            for(int x: divinds[pos]) {
                seg.update(x, {++cnt[x]});
            }
            pos--;
        }

        ans[id] = seg.query(l, r).v;
        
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