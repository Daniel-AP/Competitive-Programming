#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

struct Px {
    int exp;
    int sign;
    int i;
    bool operator>(const Px& other) const {
        if(sign != other.sign) return sign > other.sign;
        return exp > other.exp;
    }
    bool operator<(const Px& other) const {
        if(sign != other.sign) return sign < other.sign;
        return exp < other.exp;
    }
};

void solve() {

    int n; cin >> n;

    vector<int> a(n+1);
    for(int i = 1; i <= n; i++) cin >> a[i];

    bool bestNegOk = false;

    Px bestNeg{0, -1, 0};
    Px bestPos{0, 1, 0};
    Px neu{0, 1, 0};
    Px best = neu;
    Px cur = neu;

    int ansl = n, ansr = 0;

    for(int r = 1; r <= n; r++) {
        if(a[r] == 0) {
            bestNeg = {0, -1, r};
            bestPos = {0, 1, r};
            cur = neu;
            cur.i = r;
            bestNegOk = false;
        } else {

            int exp = abs(a[r])/2;
            int sign = (a[r] < 0 ? -1 : 1);

            cur.exp += exp;
            cur.sign *= sign;
            cur.i = r;

            if(cur.sign == -1 && bestNegOk) {
                Px cand{cur.exp-bestNeg.exp, 1, -1};
                if(cand > best) {
                    best = cand;
                    ansl = bestNeg.i;
                    ansr = n-r;
                }
            }

            if(cur.sign == 1) {
                Px cand{cur.exp-bestPos.exp, 1, -1};
                if(cand > best) {
                    best = cand;
                    ansl = bestPos.i;
                    ansr = n-r;
                }
            }

            if(cur.sign == -1) {
                if(cur < bestNeg || !bestNegOk) {
                    bestNeg = cur;
                    bestNegOk = true;
                }
            } else {
                if(cur < bestPos) {
                    bestPos = cur;
                }
            }

        }
    }

    cout << ansl << ' ' << ansr << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}