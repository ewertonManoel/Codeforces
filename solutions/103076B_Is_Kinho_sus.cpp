// Problem: 103076B - Is Kinho sus?
// Contest: 103076
// Language: C++20 (GCC 13-64) | Time: 46 ms | Memory: 0 KB
// Problem Link: https://codeforces.com/gym/103076/problem/B
// Submission: https://codeforces.com/gym/103076/submission/400627019

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

void solve() {
    int n; cin >> n;
    ll valid = 0;
    vector<vector<int>> list(n);
    for(int i = 0; i < n; i++) {
        int m; cin >> m;
        for(int j = 0; j < m; j++) {
            int x; cin >> x; x--;
            list[i].push_back(x);
        }
    }
    for(int mask = 0; mask < (1 << n); mask++) {
        bool ok = true;
        for(int bit = 0; bit < n; bit++) {
            if((mask >> bit) & 1) {
                for(int i : list[bit]) {
                    if((mask >> i) & 1) {
                        ok = false;
                        break;
                    }
                }
            }
            else {
                bool imposter = false;
                for(int i : list[bit]) {
                    if((mask >> i) & 1) {
                        imposter = true;
                        break;
                    }
                }
                if(!imposter) ok = false;
            }
            if(!ok) break;
        }
        if(ok) valid++;
    }
    cout << valid << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
