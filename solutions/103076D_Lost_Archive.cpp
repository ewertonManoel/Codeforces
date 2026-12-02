// Problem: 103076D - Lost Archive
// Contest: 103076
// Language: C++20 (GCC 13-64) | Time: 31 ms | Memory: 0 KB
// Problem Link: https://codeforces.com/gym/103076/problem/D
// Submission: https://codeforces.com/gym/103076/submission/400628492

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

bool ask(int l, int r) {
    cout << l << " " << r << endl;
    int ans; cin >> ans;
    return ans;
}

void answer(int x) {
    cout << "! " << x << endl;
}
void solve() {
    int n; cin >> n;
    int l = 1, r = n;
    while(l <= r) {
        int mid = l + (r - l) / 2;
        if(ask(l, mid)) r = mid - 1;
        else l = mid + 1;
    }
    answer(l);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
