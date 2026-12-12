#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define INF (1LL<<60)

// #define MOD 1000000007
// #define MOD 998244353

vector<int> pfun(const string& s) {
    int n = (int)s.size(), j = 0;
    vector<int> pi(n);

    for(int i = 1; i < n; i++) {
        while(j > 0 && s[i] != s[j]) j = pi[j-1];
        if(s[i] == s[j]) j++;
        pi[i] = j;
    }

    return pi;
}

void solve(const string& s) {

    string rs = s; reverse(all(rs));
    string t = rs+"#"+s;

    int n = s.length();
    vector<int> pi = pfun(t);
       
    string end = s.substr(0, n-pi.back());
    reverse(all(end));

    cout << s+end << '\n';

}

signed main() {

    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int t = 1;
    string s;

    while(cin >> s) solve(s);

    return 0;

}