// Problem: 106636A - Scrabble
// Contest: 106636
// Language: C++20 (GCC 13-64) | Time: 453 ms | Memory: 0 KB
// Problem Link: https://codeforces.com/gym/106636/problem/A
// Submission: https://codeforces.com/gym/106636/submission/400461287

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
const ll M1 = 1e9 + 7, M2 = 1e9 + 9;
const ll B = uniform_int_distribution<ll>(256, M1 - 1)(rng);

struct StringHash {
    int n;
    vector<ll> h1, h2, p1, p2;

    StringHash(const string& s = "") : n(s.size()) {
        h1.assign(n + 1, 0); h2.assign(n + 1, 0);
        p1.assign(n + 1, 1); p2.assign(n + 1, 1);
        for(int i = 0; i < n; i++) {
            p1[i + 1] = p1[i] * B % M1;
            p2[i + 1] = p2[i] * B % M2;
            h1[i + 1] = (h1[i] * B + s[i]) % M1;
            h2[i + 1] = (h2[i] * B + s[i]) % M2;
        }
    }

    ll query(int l, int r) {
        ll x1 = (h1[r + 1] - h1[l] * p1[r - l + 1] % M1 + M1) % M1;
        ll x2 = (h2[r + 1] - h2[l] * p2[r - l + 1] % M2 + M2) % M2;
        return (x1 << 32) | x2;
    }
};

bool cmp(string &a, string &b) {return a.size() < b.size();}

void solve() {
    const ll MOD = 1e9 + 7;

    int n; cin >> n;
    vector<string> v(n);
    vector<ll> dp(n, 1);
    vector<int> sz;
    unordered_map<ll, int> hashes;
    for(int i = 0; i < n; i++) {
        cin >> v[i];
    }

    sort(v.begin(), v.end(), cmp);
    for(int i = 0; i < n; i++) {
        if(i == 0 || v[i].size() != sz.back()) {
            sz.push_back(v[i].size());
        }
    }
    vector<int> seen(n, -1);
    for(int i = 0; i < n; i++) {
        StringHash h(v[i]);
        for(int len : sz) {
            if(len >= v[i].size()) break;
            for(int l = 0; l + len <= v[i].size(); l++) {
                ll val = h.query(l, l + len - 1);
                auto itr = hashes.find(val);
                if(itr != hashes.end()) {
                    int idx = itr->second;
                    if(seen[idx] == i) continue;
                    seen[idx] = i;
                    dp[i] = (dp[i] + dp[idx]) % MOD;
                }
            }
        }
        hashes[h.query(0, v[i].size() - 1)] = i;
    }
    ll ans = 0;
    for(int i = 0; i < n; i++) {
        if(seen[i] == -1) ans = (ans + dp[i]) % MOD;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
