// Problem: 102020D - Dumb feature
// Contest: 102020
// Language: C++20 (GCC 13-64) | Time: 109 ms | Memory: 63900 KB
// Problem Link: https://codeforces.com/gym/102020/problem/D
// Submission: https://codeforces.com/gym/102020/submission/400570246

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
const ll MOD = 1e9 + 7;

struct Trie {
    vector<array<int, 10>> nxt;
    vector<int> pref, end_cnt;

    Trie() : nxt(1), pref(1, 0), end_cnt(1, 0) {}

    void insert(const string &s) {
        int u = 0;
        pref[0]++;
        for(char c : s) {
            int idx = c - '0';
            if(!nxt[u][idx]) {
                nxt[u][idx] = nxt.size();
                nxt.push_back({}); pref.push_back(0); end_cnt.push_back(0);
            }
            u = nxt[u][idx];
            pref[u]++;
        }
        end_cnt[u]++;
    }

    int count_pref(const string& s) {
        int u = 0;
        for(char c : s) {
            int idx = c - '0';
            if(!nxt[u][idx]) return 0;
            u = nxt[u][idx];
        }
        return pref[u];
    }
};

void solve() {
    int n, q; cin >> n >> q;
    Trie t;
    vector<int> v(26, 0);
    v[0] = v[1] = v[2] = 2;
    v[3] = v[4] = v[5] = 3;
    v[6] = v[7] = v[8] = 4;
    v[9] = v[10] = v[11] = 5;
    v[12] = v[13] = v[14] = 6;
    v[15] = v[16] = v[17] = v[18] = 7;
    v[19] = v[20] = v[21] = 8;
    v[22] = v[23] = v[24] = v[25] = 9;

    for(int i = 0; i < n; i++) {
        string s; cin >> s;
        string s_num;
        for(char c : s) {
            s_num += v[c - 'a'] + '0';
        }
        t.insert(s_num);
    }

    while(q--) {
        string s; cin >> s;
        cout << t.count_pref(s) << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    solve();
}
