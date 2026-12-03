// Problem: 102448D - Drinking to turn red
// Contest: 102448
// Language: C++20 (GCC 13-64) | Time: 109 ms | Memory: 0 KB
// Problem Link: https://codeforces.com/gym/102448/problem/D
// Submission: https://codeforces.com/gym/102448/submission/400682345

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;

void solve() {
    int n; ll x0, y0; cin >> n >> x0 >> y0;
    vector<pair<ld, ld>> dist(n);
    for(int i = 0; i < n; i++) {
        ll x, y, r; cin >> x >> y >> r;
        ld d = sqrt((x - x0) * (x - x0) + (y - y0) * (y - y0)) - r;
        dist[i] = {d, r};
    }
    sort(dist.begin(), dist.end());
    ld radius = dist[0].first, length = dist[0].first;
    for(int i = 0; i < n; i++) {
        if(dist[i].first > length) {
            radius += dist[i].first - length;
            length += dist[i].first - length;
        }
        length += dist[i].second;
    }

    cout << fixed << setprecision(10) << radius << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
