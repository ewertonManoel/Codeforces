// Problem: 101628E - Equivalent
// Contest: 101628
// Language: C++20 (GCC 13-64) | Time: 31 ms | Memory: 0 KB
// Problem Link: https://codeforces.com/gym/101628/problem/E
// Submission: https://codeforces.com/gym/101628/submission/400680709

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

void solve() {
    string s; cin >> s;
    int k; cin >> k;
    ll ans = 0; 
    for(int i = 0; i < s.size(); i++) {
        int l = i, r = i;
        int cnt = 0;
        while(l >= 0 && r < (int)s.size()) {
            if(l != r && s[l] != s[r]) cnt++;
            if(cnt > k) break;
            ans++;
            l--; r++;
        }
    }

    for(int i = 0; i < (int)s.size() - 1; i++) {
        int l = i, r = i + 1;
        int cnt = 0;
        while(l >= 0 && r < (int)s.size()) {
            if(l != r && s[l] != s[r]) cnt++;
            if(cnt > k) break;
            ans++;
            l--; r++;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
