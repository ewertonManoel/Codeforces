// Problem: 102020M - Marvelous Necklace
// Contest: 102020
// Language: C++20 (GCC 13-64) | Time: 46 ms | Memory: 0 KB
// Problem Link: https://codeforces.com/gym/102020/problem/M
// Submission: https://codeforces.com/gym/102020/submission/400567450

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

void solve() {
    string s; cin >> s;
    int n = s.size();
    if(s.size() & 1) {
        cout << "NO\n";
        return;
    }
    int total_a = 0;
    for(int i = 0; i < n; i++) {
        if(s[i] == 'A') total_a++;
    }
    if(total_a & 1) {
        cout << "NO\n";
        return;
    }
    int k = s.size() / 2;
    int a_count = 0;
    for(int i = 0; i < k; i++) {
        if(s[i] == 'A') a_count++;
    }
    if(a_count == total_a / 2) {
        cout << "YES\n";
        cout << k << " " << 2 * k << '\n';
        return;
    }
    s += s;
    for(int r = k; r < n - 1 + k; r++) {
        if(s[r] == 'A') a_count++;
        if(s[r - k] == 'A') a_count--;
        if(a_count == total_a / 2) {
            cout << "YES\n";
            cout << r - k + 2 << " " << r + 2 << '\n';
            return;
        }
    }
    cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
