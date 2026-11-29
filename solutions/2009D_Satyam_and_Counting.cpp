// Problem: 2009D - Satyam and Counting
// Contest: 2009 | Rating: 1400 | Tags: geometry, math
// Language: C++20 (GCC 13-64) | Time: 156 ms | Memory: 6600 KB
// Problem Link: https://codeforces.com/contest/2009/problem/D
// Submission: https://codeforces.com/contest/2009/submission/400333345

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

void solve() {
    int n; cin >> n;
    set<pair<int, int>> points;
    for(int i = 0; i < n; i++) {
        int x, y; cin >> x >> y;
        points.insert({x, y});
    }
    ll total = 0;
    for(auto [x, y] : points) {
        if(y == 0 && points.find({x, 1}) != points.end()) total += n - 2;
        if(points.find({x-1, y ^ 1}) != points.end() && points.find({x+1, y ^ 1}) != points.end()) total++; 
    }
    cout << total << '\n';
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; cin >> t; while(t--) solve();
}
