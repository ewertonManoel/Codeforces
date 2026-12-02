// Problem: 103076C - Cellular Automaton
// Contest: 103076
// Language: C++20 (GCC 13-64) | Time: 46 ms | Memory: 0 KB
// Problem Link: https://codeforces.com/gym/103076/problem/C
// Submission: https://codeforces.com/gym/103076/submission/400642213

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

int to_decimal(string& s) {
    int pot = 1, ans = 0;
    for(int i = (int)s.size() - 1; i >= 0; i--) {
        int bit = s[i] - '0';
        ans += bit * pot;
        pot <<= 1;
    }
    return ans;
}

void solve() {
    int n, k, q; cin >> n >> k >> q;
    string s1; cin >> s1;
    string s; cin >> s;
    while(q--) {
        string s_cpy = s;
        for(int i = 0; i < n; i++) {
            string temp;
            for(int l = ((((i - k) % n) + n) % n); l != (i + k) % n; l = (l + 1) % n) {
                temp += s_cpy[l];
            }
            temp += s_cpy[(i + k) % n];
            int val = to_decimal(temp);
            s[i] = s1[(int)s1.size() - 1 - val];
        }
    }
    cout << s << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
