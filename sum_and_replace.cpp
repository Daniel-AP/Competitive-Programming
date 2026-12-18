#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

const int N = 1000000;

vector<int> spf(N+1);

void sieve() {

    for(int i = 2; i <= N; i++) spf[i] = i;

    for(int i = 2; i*i <= N; i++) {
        if(spf[i] == i) {
            for(int j = i*i; j <= N; j += i) {
                if(spf[j] == j) spf[j] = i;
            }
        }
    }

}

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

    int n, m; cin >> n >> m;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    set<pair<int, int>> st;

    for(int i = 0; i < n; i++) st.insert({i, a[i]});

    SegTree seg(n);
    for(int i = 0; i < n; i++) seg.s[i+seg.n] = {a[i]};
    for(int i = n-1; i > 0; i--) seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];

    auto D = [&](int x) -> int {
        int ans = 1;
        while(spf[x]) {
            int p = spf[x], cnt = 1;
            while(spf[x] && spf[x] == p) cnt++, x /= p;
            ans *= cnt;
        }
        return ans;
    };

    while(m--) {
        int t, l, r; cin >> t >> l >> r;
        if(t == 1) {
            vector<pair<int, int>> b;
            auto it = st.lower_bound({l-1, 0});
            if(it == st.end()) continue;
            for(; it != st.end() && it->first < r; it++) b.push_back(*it);
            for(auto [i, x]: b) {
                int d = D(x);
                st.erase({i, x});
                if(d != x) {
                    seg.update(i, {d});
                    st.insert({i, d});
                }
            }
        } else {
            cout << seg.query(l-1, r).v << '\n';
        }
    }
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    sieve();

    while(t--) solve();

    return 0;

}