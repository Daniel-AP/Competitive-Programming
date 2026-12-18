#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

map<int, int> primeFactors(int n) {

    map<int, int> factors;

    while(n%2 == 0) {
        factors[2]++;
        n /= 2;
    }

    while(n%3 == 0) {
        factors[3]++;
        n /= 3;
    }

    for(int i = 5; i*i <= n; i += 6) {
        while(n%i == 0) {
            factors[i]++;
            n /= i;
        }
        while(n%(i+2) == 0) {
            factors[i+2]++;
            n /= (i+2);
        }
    }

    if(n != 1) factors[n]++;

    return factors;

}

void solve() {

    int a, b; cin >> a >> b;

    auto factsA = primeFactors(a);
    auto factsB = primeFactors(b);

    set<int> keys;

    for(auto [k, _]: factsA) keys.insert(k);
    for(auto [k, _]: factsB) keys.insert(k);

    int ans = INF;

    for(int x: keys) {
        if(factsA[x] == factsB[x]) continue;
        int mn = min(factsA[x], factsB[x])+1;
        int cur = 1;
        for(int i = 0; i < mn; i++) cur *= x;
        ans = min(ans, cur);
    }

    cout << (ans == INF ? -1 : ans) << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    cin >> t;

    while(t--) solve();

    return 0;

}