#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

#define MOD 1000000007
// #define MOD 998244353

struct Mono {
    int v;
    static Mono zero() { return {0LL}; }
};

Mono operator+(Mono a, Mono b) { return {(a.v+b.v)%MOD}; }

struct SegTree {
    int n;
    vector<Mono> s;

    SegTree(int n) : n(n), s(2*n, Mono::zero()) {}

    Mono query(int pos) {
        Mono ans = Mono::zero();
        for (pos += n; pos; pos >>= 1) ans = ans+s[pos];
        return ans;
    }

    // [l, r)
    void update(int l, int r, int v) {
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l&1) s[l] = s[l]+Mono{v}, l++;
            if (r&1) r--, s[r] = s[r]+Mono{v};
        }
    }
};

void solve() {

    int n; cin >> n;

    vector<vector<int>> adj(n+1);
    for(int i = 2; i <= n; i++) {
        int p; cin >> p;
        adj[p].push_back(i);
        adj[i].push_back(p);
    }

    vector<int> tin(n+1), tout(n+1), depth(n+1);
    int timer = 0;

    auto dfs = [&](auto& self, int u, int p, int d = 0) -> void {
        tin[u] = timer++;
        depth[u] = d;
        for(int v: adj[u]) {
            if(v == p) continue;
            self(self, v, u, d+1);
        }
        tout[u] = timer;
    };

    dfs(dfs, 1, -1);

    SegTree seg(n), segk(n);

    int q; cin >> q;

    while(q--) {
        int op; cin >> op;
        if(op == 1) {
            int v, x, k; cin >> v >> x >> k;
            segk.update(tin[v], tout[v], k);
            seg.update(tin[v], tout[v], (x+(k*depth[v]%MOD)+MOD)%MOD);
        } else {
            int v; cin >> v;
            cout << (seg.query(tin[v]).v-(depth[v]*segk.query(tin[v]).v%MOD)+MOD)%MOD << '\n';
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