// Select k elements to maximize sum(v) / sum(w)
#include <bits/stdc++.h>
using ll = long long;
using ld = long double;
using namespace std;

void go() {
    int n, k;
    cin >> n >> k;
    pair<ll, ll> a[n];
    for (int i=0; i<n; ++i)
        cin >> a[i].first >> a[i].second;
    ll v{}, w{1};
    while (true) {
        ll sumV{}, sumW{};
        sort(a, a+n, [&](pair<ll, ll> &a, pair<ll, ll> &b) {
            return a.first * w - a.second * v > b.first * w - b.second * v;
        });
        for (int i=0; i<k; ++i) {
            sumV += a[i].first;
            sumW += a[i].second;
        }
        if (v == sumV && w == sumW)
            break;
        v = sumV;
        w = sumW;
    }
    ll gc = gcd(v, w);
    v /= gc;
    w /= gc;
    cout << v << ' ' << w << '\n';
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc = 1;
    // cin >> tc;
    while (tc--){
        go();
    }
}
