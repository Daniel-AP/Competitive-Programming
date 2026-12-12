#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

void solve() {

    auto calcR = [&](int r0, int r1, int r2) {
        return 4*r0+3*r1+2*r2;
    };

    auto calcRy = [&](int k, int a, int b, int c) {
        return 10*k+2*a+b+c;
    };

    array<map<string, int>, 3> bonusByTeam{};
    array<int, 50> bonusPointsByPlace{};

    for(int i = 50; i >= 11; i--) {
        bonusPointsByPlace[i-1] = 50-i+1;
    }

    bonusPointsByPlace[10-1] = 42;
    bonusPointsByPlace[9-1] = 44;
    bonusPointsByPlace[8-1] = 46;
    bonusPointsByPlace[7-1] = 48;
    bonusPointsByPlace[6-1] = 50;
    bonusPointsByPlace[5-1] = 53;
    bonusPointsByPlace[4-1] = 57;
    bonusPointsByPlace[3-1] = 62;
    bonusPointsByPlace[2-1] = 68;
    bonusPointsByPlace[1-1] = 80;

    auto processYear = [&](int y) -> array<int, 4> {

        int n; cin >> n;
        int k = 0;

        for(int i = 0; i < n; i++) {

            string name; cin >> name;
            int problems, place; cin >> problems >> place;
            
            k = max(k, problems);
            if(place <= 50) bonusByTeam[y][name] = bonusPointsByPlace[place-1];

        }

        vector<int> bonuses;

        for(auto [_, bonus]: bonusByTeam[y]) {
            bonuses.push_back(bonus);
        }

        sort(all(bonuses));
        reverse(all(bonuses));

        int a = bonuses.size() > 0 ? bonuses[0] : 0;
        int b = bonuses.size() > 1 ? bonuses[1] : 0;
        int c = bonuses.size() > 2 ? bonuses[2] : 0;

        return {k, a, b, c};

    };

    auto [k0, a0, b0, c0] = processYear(0);
    auto [k1, a1, b1, c1] = processYear(1);
    auto [k2, a2, b2, c2] = processYear(2);

    int r0 = calcRy(k0, a0, b0, c0);
    int r1 = calcRy(k1, a1, b1, c1);
    int r2 = calcRy(k2, a2, b2, c2);

    cout << calcR(r0, r1, r2) << '\n';
    
}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;

    while(t--) solve();

    return 0;

}