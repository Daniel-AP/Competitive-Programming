#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct MonoOR {
    int n;
    static MonoOR zero() { return {0LL}; }
};

MonoOR operator+(MonoOR a, MonoOR b) {
    return {a.n|b.n};
}

struct SegTreeOR {
    int n;
    vector<MonoOR> s;

    SegTreeOR(int n) : n(n), s(2*n, MonoOR::zero()) {}

    MonoOR query(int pos) {
        MonoOR ans = MonoOR::zero();
        for (pos += n;pos ; pos >>= 1) ans = ans+s[pos];
        return ans;
    }

    // [l, r)
    void update(int l, int r, int q) {
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l&1) s[l] = s[l]+MonoOR{q}, l++;
            if (r&1) r--, s[r] = s[r]+MonoOR{q};
        }
    }
};

struct MonoAND {
    int n;
    static MonoAND zero() { return {(1LL<<31)-1}; }
};

MonoAND operator+(MonoAND a, MonoAND b) {
    return {a.n&b.n};
}

struct SegTreeAND {
    int n;
    vector<MonoAND> s;

    SegTreeAND(int n) : n(n), s(2*n, MonoAND::zero()) {}

    void update(int pos, MonoAND val) {
        for (s[pos += n] = val; pos >>= 1;) s[pos] = s[pos<<1]+s[pos<<1|1];
    }

    // [l, r)
    MonoAND query(int l, int r) {
        MonoAND lv = MonoAND::zero(), rv = MonoAND::zero();
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l&1) lv = lv+s[l++];
            if (r&1) rv = s[--r]+rv;
        }
        return lv+rv;
    }
};

void solve() {

    int n, m; cin >> n >> m;

    SegTreeOR segOR(n);

    vector<array<int, 3>> qs(m);

    for(int i = 0; i < m; i++) {
        int l, r, q; cin >> l >> r >> q;
        l--;
        segOR.update(l, r, q);
        qs[i] = {l, r, q};
    }

    SegTreeAND segAND(n);
    
    for(int i = 0; i < n; i++) {
        segAND.s[i+segAND.n] = {segOR.query(i).n};
    }

    for(int i = n-1; i > 0; i--) {
        segAND.s[i] = segAND.s[i<<1]+segAND.s[i<<1|1];
    }

    for(int i = 0; i < m; i++) {
        if(segAND.query(qs[i][0], qs[i][1]).n != qs[i][2]) return void(cout << "NO" << '\n');
    }

    cout << "YES" << '\n';
    for(int i = 0; i < n; i++) cout << segOR.query(i).n << ' ';
    cout << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}