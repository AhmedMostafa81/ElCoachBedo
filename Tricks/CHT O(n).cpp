#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// Min-CHT. Requirements:
//   add(k, m): slopes must be NON-INCREASING over calls
//   query(x):  x must be NON-DECREASING over calls  (O(1) amortized)
//   queryBS(x): any x, O(log n)

// MAX: add(k, -m), -query(x)
// Add NON-DECREASING: add(-k, m), query(-x)
struct CHT {
    struct Line {
        ll k, m;
        ll eval(ll x) const { return k * x + m; }
    };
    vector<Line> h;
    int ptr = 0;

    // true if b is never strictly best between a and c (slopes a.k > b.k > c.k)
    static bool bad(const Line& a, const Line& b, const Line& c) {
        return (__int128)(c.m - a.m) * (a.k - b.k) <= (__int128)(b.m - a.m) * (a.k - c.k);
    }

    void add(ll k, ll m) {
        Line nw{k, m};
        if (!h.empty() && h.back().k == k) {   // equal slope: keep smaller intercept
            if (h.back().m <= m) return;
            h.pop_back();
        }
        while (h.size() >= 2 && bad(h[h.size() - 2], h.back(), nw)) h.pop_back();
        h.push_back(nw);
        ptr = min(ptr, (int)h.size() - 1);
    }

    ll query(ll x) {                            // monotone x (non-decreasing)
        assert(!h.empty());
        while (ptr + 1 < (int)h.size() && h[ptr + 1].eval(x) <= h[ptr].eval(x)) ptr++;
        return h[ptr].eval(x);
    }

    ll queryBS(ll x) {                          // arbitrary x
        assert(!h.empty());
        int lo = 0, hi = (int)h.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (h[mid].eval(x) <= h[mid + 1].eval(x)) hi = mid;
            else lo = mid + 1;
        }
        return h[lo].eval(x);
    }
};
