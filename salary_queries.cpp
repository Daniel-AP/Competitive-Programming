#include <bits/stdc++.h>
using namespace std;

#define int int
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

    vector<int> p(n);
    for(int i = 0; i < n; i++) cin >> p[i];

    vector<tuple<char, int, int>> qs(q);

    for(int i = 0; i < q; i++) {
        char ch; cin >> ch;
        int a, b; cin >> a >> b;
        qs[i] = {ch, a, b};
    }

    vector<int> v;
    v.reserve(n+2*q);

    for(int i = 0; i < n; i++) {
        v.push_back(p[i]);
    }

    for(int i = 0; i < q; i++) {
        if(get<0>(qs[i]) == '?') v.push_back(get<1>(qs[i]));
        v.push_back(get<2>(qs[i]));
    }

    sort(all(v));
    v.erase(unique(all(v)), v.end());

    unordered_map<int, int> ind;
    ind.reserve(v.size());

    int i = 0;
    for(int x: v) ind[x] = i++;

    int m = ind.size();

    SegTree seg(m);
    
    for(int i = 0; i < n; i++) {
        seg.s[ind[p[i]]+seg.n].v++;
    }

    for(int i = m-1; i > 0; i--) {
        seg.s[i] = seg.s[i<<1] + seg.s[i<<1|1];
    }

    for(int i = 0; i < q; i++) {
        if(get<0>(qs[i]) == '!') {
            if(p[get<1>(qs[i])-1] == get<2>(qs[i])) continue;
            int cnt1 = seg.s[ind[p[get<1>(qs[i])-1]]+seg.n].v;
            int cnt2 = seg.s[ind[get<2>(qs[i])]+seg.n].v;
            seg.update(ind[p[get<1>(qs[i])-1]], {cnt1-1});
            seg.update(ind[get<2>(qs[i])], {cnt2+1});
            p[get<1>(qs[i])-1] = get<2>(qs[i]);
        } else {
            cout << seg.query(ind[get<1>(qs[i])], ind[get<2>(qs[i])]+1).v << '\n';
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