// Problem: 102020F - Fairy, the treacherous mailman
// Contest: 102020
// Language: C++20 (GCC 13-64) | Time: 93 ms | Memory: 4500 KB
// Problem Link: https://codeforces.com/gym/102020/problem/F
// Submission: https://codeforces.com/gym/102020/submission/400569123

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
const ll MOD = 1e9 + 7;

void solve() {
    int n; cin >> n;
    vector<ll> dp(1 << n, 0); dp[0] = 1;
    for(int mask = 0; mask < (1 << n); mask++) {
        int idx = __builtin_popcount(mask);
        for(int bit = 0; bit < n; bit++) {
            if(mask & (1 << bit) || bit == idx) continue;
            dp[mask | (1 << bit)] = (dp[mask | (1 << bit)] + dp[mask]) % MOD;
        }
    }
    cout << dp[(1 << n) - 1] << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
