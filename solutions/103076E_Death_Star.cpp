// Problem: 103076E - Death Star
// Contest: 103076
// Language: C++20 (GCC 13-64) | Time: 234 ms | Memory: 20300 KB
// Problem Link: https://codeforces.com/gym/103076/problem/E
// Submission: https://codeforces.com/gym/103076/submission/400650995

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
const ll INF = 1e18;

int sgn(ll x) { return (x > 0) - (x < 0); }

struct pt {
    ll x, y;
    pt(ll x = 0, ll y = 0) : x(x), y(y) {}

    pt operator+(pt o) const { return pt(x + o.x, y + o.y); }
    pt operator-(pt o) const { return pt(x - o.x, y - o.y); }
    pt operator*(ll k) const { return pt(x * k, y * k); }

    ll dot(pt o) const { return x * o.x + y * o.y; }
    ll cross(pt o) const { return x * o.y - y * o.x; }
    ll cross(pt a, pt b) const { return (a.x - x) * (b.y - y) - (a.y - y) * (b.x - x); }

    ll dist2() const { return x * x + y * y; }
    double len() const { return hypot(x, y); }

    bool operator<(pt o) const { return tie(x, y) < tie(o.x, o.y); }
    bool operator==(pt o) const { return tie(x, y) == tie(o.x, o.y); }
    bool operator!=(pt o) const { return tie(x, y) != tie(o.x, o.y); }
};

int orientation(pt a, pt b, pt c) { return sgn(a.cross(b, c)); }

bool cw(pt a, pt b, pt c, bool include_collinear = false) {
    int o = orientation(a, b, c);
    return o < 0 || (include_collinear && o == 0);
}

bool ccw(pt a, pt b, pt c, bool include_collinear = false) {
    int o = orientation(a, b, c);
    return o > 0 || (include_collinear && o == 0);
}

ll half(pt p) {
    if (p.x == 0 && p.y == 0) return -1;
    return p.y < 0 || (p.y == 0 && p.x < 0);
}

bool cmp_ang(pt p, pt q) {
    ll hp = half(p), hq = half(q);
    if (hp != hq) return hp < hq;
    ll c = p.cross(q);
    if (c != 0) return c > 0;
    return p.dist2() < q.dist2();
}

void polar_sort(vector<pt>& v, pt o = {0, 0}) {
    for (pt& p : v) p = p - o;
    sort(v.begin(), v.end(), cmp_ang);
    for (pt& p : v) p = p + o;
}

bool same_ray(pt a, pt b, pt p) { return (half(b) == half(p)) && a.cross(b, p) == 0; }

vector<ll> v_kadane;
vector<vector<ll>> dp;

ll kadane_dp(int i, bool started) {
    if (i == (int)v_kadane.size()) return started ? 0 : -INF;
    if (dp[i][started] != -INF - 1) return dp[i][started];

    ll take = v_kadane[i] + kadane_dp(i + 1, 1);
    if (!started) {
        ll skip = kadane_dp(i + 1, started);
        return dp[i][started] = max(take, skip);
    }
    else {
        ll stop = 0;
        return dp[i][started] = max(take, stop);
    }
}

ll kadane(vector<ll>& a) {
    v_kadane = a;
    dp.assign(v_kadane.size(), vector<ll>(2, -INF - 1));
    return kadane_dp(0, 0);
}

void solve() {
    int n; cin >> n;
    vector<pt> points(n);
    vector<ll> v;
    map<pt, ll> mp;
    for(int i = 0; i < n; i++) {
        ll x, y, a, b; cin >> x >> y >> a >> b;
        pt p(x, y);
        points[i] = p;
        mp[p] = a - b; 
    }
    polar_sort(points);
    ll cur = 0;
    for(int i = 0; i < n; i++) {
        if(i == 0 || !same_ray({0, 0}, points[i], points[i-1])) {
            v.push_back(cur);
            cur = mp[points[i]];
        }
        else {
            cur += mp[points[i]];
        }
    }
    v.push_back(cur);
    vector<ll> v_neg = v;
    for(ll& i : v_neg) i = -i; 
    ll ans = max(kadane(v), accumulate(v.begin(), v.end(), 0LL) + kadane(v_neg)); 
    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1; while(t--) solve();
}
