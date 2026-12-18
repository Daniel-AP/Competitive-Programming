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

    vector<int> x(n);
    for(int i = 0; i < n; i++) cin >> x[i];

    vector<array<int, 3>> qs(q);

    for(int i = 0; i < q; i++) {
        int a, b; cin >> a >> b;
        a--, b--;
        qs[i] = {a, b, i};
    }

    sort(all(qs), [&](auto& qa, auto& qb) { return qa[1] < qb[1]; });

    vector<int> ans(q);

    int j = 0;

    SegTree seg(n);
    map<int, int> last;

    for(int i = 0; i < q; i++) {
        while(j <= qs[i][1]) {
            if(last.contains(x[j])) {
                seg.update(last[x[j]], {0LL});
            }
            last[x[j]] = j;
            seg.update(last[x[j]], {1LL});
            j++;
        }
        ans[qs[i][2]] = seg.query(qs[i][0], qs[i][1]+1).v;
    }

    for(int i = 0; i < q; i++) cout << ans[i] << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}