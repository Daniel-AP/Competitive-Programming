#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    int N; cin >> N;
    double T; cin >> T;

    vector<double> prio, nonprio;

    for(int i = 0; i < N; i++) {
        char c; cin >> c;
        double x; cin >> x;
        if(c == 'P') prio.push_back(x);
        else nonprio.push_back(x);
    }

    double t = 0;

    auto getMbs = [&]() -> array<double, 2> {

        double priombs = 0, nonpriombs = 0;

        if(!prio.empty() && !nonprio.empty()) priombs = 0.75*T/prio.size(), nonpriombs = 0.25*T/nonprio.size();
        else if(!prio.empty()) priombs = T/prio.size();
        else if(!nonprio.empty()) nonpriombs = T/nonprio.size();

        return {priombs, nonpriombs};

    };

    auto t2nxEnd = [&]() -> double {

        auto [priombs, nonpriombs] = getMbs();
        double mnPriosz = INF, mnNonpriosz = INF;

        for(auto sz: prio) mnPriosz = min(mnPriosz, sz);
        for(auto sz: nonprio) mnNonpriosz = min(mnNonpriosz, sz);

        double ans = INF;

        if(priombs != 0) ans = min(ans, mnPriosz/priombs);
        if(nonpriombs != 0) ans = min(ans, mnNonpriosz/nonpriombs);

        return ans;

    };

    auto szAfterT = [&](double t) -> array<vector<double>, 2> {

        auto [priombs, nonpriombs] = getMbs();

        vector<double> nxPrio, nxNonPrio;
        double downloadedPrio = priombs*t, downloadedNonprio = nonpriombs*t;

        for(auto sz: prio) {
            if(sz-downloadedPrio <= 1e-5) continue;
            nxPrio.push_back(sz-downloadedPrio);
        }

        for(auto sz: nonprio) {
            if(sz-downloadedNonprio <= 1e-5) continue;
            nxNonPrio.push_back(sz-downloadedNonprio);
        }

        return {nxPrio, nxNonPrio};

    };

    while(!prio.empty() || !nonprio.empty()) {
        double t2end = t2nxEnd();
        auto [nxPrio, nxNonPrio] = szAfterT(t2end);
        prio = nxPrio, nonprio = nxNonPrio;
        t += t2end;
    }

    cout << setprecision(12) << fixed << t << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}