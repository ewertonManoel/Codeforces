// Problem: 103076I - Covid Country
// Contest: 103076
// Language: C++20 (GCC 13-64) | Time: 171 ms | Memory: 5600 KB
// Problem Link: https://codeforces.com/gym/103076/problem/I
// Submission: https://codeforces.com/gym/103076/submission/400637890

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

struct Fenwick {
    vector<ll> bit;
    Fenwick(int n = 0) : bit(n) {}
    void add(int i, ll v) {for(; i < bit.size(); i |= i + 1) bit[i] += v;}
    ll query(int i) {ll s = 0; for(; i >= 0; i = (i & (i + 1)) - 1) s += bit[i]; return s;}
};

vector<ll> compress(vector<ll>& v) {
    vector<ll> vals = v;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    return vals;
}

ll get_idx(ll x, vector<ll>& table) {return (lower_bound(table.begin(), table.end(), x) - table.begin());}

void solve() {
    int q, n; cin >> q >> n;
    vector<ll> v(n, 0);
    vector<vector<ll>> queries(q);
    vector<ll> table(1, 0);
    
    for(int i = 0; i < q; i++) {
        int type; cin >> type;
        queries[i].push_back(type);
        if(type == 1) {
            int id; ll x; cin >> id >> x;
            queries[i].push_back(id);
            queries[i].push_back(x);
            v[id] += x;
            table.push_back(v[id]);
        }
        else {
            ll k; cin >> k;
            queries[i].push_back(k);
            table.push_back(k);
        }
    }
    v.assign(n, 0);
    table = compress(table);
    int sz = table.size();
    Fenwick f(sz); f.add(0, n);
    for(int i = 0; i < q; i++) {
        ll type = queries[i][0];
        if(type == 1) {
            ll id = queries[i][1], x = queries[i][2];
            ll prev_val = get_idx(v[id], table), val = get_idx(v[id] + x, table);
            f.add(prev_val, -1); f.add(val, 1);
            v[id] += x;
        }
        else {
            ll k = queries[i][1];
            ll val = get_idx(k, table);
            ll ans = n - f.query(val);
            cout << ans << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
