#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

#define MOD 1000000007
// #define MOD 998244353

const int N = 4;

struct Mono {
    array<array<int, N>, N> subs;
    static Mono zero() { return {{}}; }
};

Mono operator+(const Mono& a, const Mono& b) {

    Mono mono{};

    for(int i = 0; i < N; i++) {
        for(int j = i; j < N; j++) {
            mono.subs[i][j] = (a.subs[i][j]+b.subs[i][j])%MOD;
            for(int k = i; k < j; k++) {
                mono.subs[i][j] += (a.subs[i][k]*b.subs[k+1][j])%MOD;
                mono.subs[i][j] %= MOD;
            }
        }
    }

    return mono;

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

    int n, q; cin >> n >> q;
    string s; cin >> s;

    SegTree seg(n);
    string t = "keko";

    for(int i = 0; i < n; i++) {

        if(t.find(s[i]) == string::npos) continue;
        
        Mono mono{};

        if(s[i] == 'k') mono.subs[0][0] = mono.subs[2][2] = 1;
        else if(s[i] == 'e') mono.subs[1][1] = 1;
        else mono.subs[3][3] = 1;

        seg.s[i+seg.n] = move(mono);

    }

    for(int i = n-1; i > 0; i--) {
        seg.s[i] = seg.s[i<<1]+seg.s[i<<1|1];
    }

    while(q--) {
        int l, r; cin >> l >> r;
        l--;
        cout << seg.query(l, r).subs[0][N-1] << '\n';
    }
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}