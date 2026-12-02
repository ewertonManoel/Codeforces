// Problem: 103076H - 8 Game
// Contest: 103076
// Language: C++20 (GCC 13-64) | Time: 671 ms | Memory: 57200 KB
// Problem Link: https://codeforces.com/gym/103076/problem/H
// Submission: https://codeforces.com/gym/103076/submission/400650893

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
const ll INF = 1e18;

ll dijkstra(int src, int ed, vector<vector<pair<int, ll>>>& adj) {
    int n = adj.size();
    vector<ll> dist(n, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while(!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if(d > dist[u]) continue;
        
        for(auto [v, w] : adj[u]) {
            if(dist[u] + w >= dist[v]) continue;
            dist[v] = dist[u] + w;
            pq.push({dist[v], v});
        }
    }
    return dist[ed];
}

ll to_ll(array<int, 9>& v) {
    ll val = 0, pot = 1;
    for(int i = 0; i < 9; i++) {
        val += v[i] * pot;
        pot *= 10;
    }
    return val;
}

void solve() {
    array<int, 9> ed_v = {1, 2, 3, 4, 5, 6, 7, 8, 0};
    array<int, 9> perm; iota(perm.begin(), perm.end(), 0);
    array<int, 9> initial;
    array<int, 8> costs;
    map<ll, int> mp; 
    for(int i = 0; i < 9; i++) cin >> initial[i];
    for(int i = 0; i < 8; i++) cin >> costs[i];
    int sz = 0; do { mp[to_ll(perm)] = sz++; } while(next_permutation(perm.begin(), perm.end()));
    iota(perm.begin(), perm.end(), 0);

    vector<vector<pair<int, ll>>> adj(sz);
    do {
        int u = mp[to_ll(perm)];
        for(int i = 0; i < 9; i++) {
            if(i % 3 != 2 && perm[i + 1] == 0) {
                int c1 = costs[perm[i]-1];
                swap(perm[i], perm[i+1]);
                int v = mp[to_ll(perm)];
                adj[u].emplace_back(v, c1);
                adj[v].emplace_back(u, c1);
                swap(perm[i], perm[i+1]);
            }

            if(i < 6 && perm[i + 3] == 0) {
                int c1 = costs[perm[i]-1];
                swap(perm[i], perm[i+3]);
                int v = mp[to_ll(perm)];
                adj[u].emplace_back(v, c1);
                adj[v].emplace_back(u, c1);
                swap(perm[i], perm[i+3]);
            }
        }
    } while(next_permutation(perm.begin(), perm.end()));
    
    int src = mp[to_ll(initial)], ed = mp[to_ll(ed_v)];
    ll ans = dijkstra(src, ed, adj);
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
