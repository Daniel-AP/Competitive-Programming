#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1000000000)

// #define MOD 1000000007
// #define MOD 998244353

struct Mono {
    int mxss, mxpx, mxsx, s;
    static Mono zero() { return {-INF, -INF, -INF, 0}; }
};

Mono operator+(Mono a, Mono b) {

    int mxss = max({a.mxss, b.mxss, a.mxsx+b.mxpx});
    int mxpx = max(a.mxpx, a.s+b.mxpx);
    int mxsx = max(b.mxsx, b.s+a.mxsx);
    int s = a.s+b.s;

    return {mxss, mxpx, mxsx, s};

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

    int n; cin >> n;

    vector<int> a(n);
    for(int i = 0; i < n; i++) cin >> a[i];

    vector<int> lgte(n, -1), rgte(n, n);
    stack<int> stk;

    for(int i = 0; i < n; i++) {
        while(!stk.empty() && a[stk.top()] <= a[i]) stk.pop();
        if(!stk.empty()) lgte[i] = stk.top();
        stk.push(i);
    }

    while(!stk.empty()) stk.pop();

    for(int i = n-1; i >= 0; i--) {
        while(!stk.empty() && a[stk.top()] <= a[i]) stk.pop();
        if(!stk.empty()) rgte[i] = stk.top();
        stk.push(i);
    }

    for(int i = 0; i < n; i++) lgte[i]++, rgte[i]--;

    SegTree seg(n);
    for(int i = 0; i < n; i++) seg.s[i+seg.n] = {a[i], a[i], a[i], a[i]};
    for(int i = n-1; i > 0; i--) seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];

    for(int i = 0; i < n; i++) {
        auto res = seg.query(lgte[i], rgte[i]+1);
        if(res.mxss > a[i]) return void(cout << "NO" << '\n');
    }

    cout << "YES" << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}