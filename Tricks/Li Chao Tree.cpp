struct Line { long long m, b; long long at(long long x) const { return m*x + b; } };

struct LiChao {
    int n; vector<Line> t;
    LiChao(int n) : n(n), t(4*n, {0, (long long)4e18}) {}
    void add(Line nw, int v, int l, int r) {
        int mid = (l + r) / 2;
        if (nw.at(mid) < t[v].at(mid)) swap(nw, t[v]);
        if (l == r) return;
        if (nw.at(l) < t[v].at(l)) add(nw, 2*v, l, mid);
        else if (nw.at(r) < t[v].at(r)) add(nw, 2*v+1, mid+1, r);
    }
    long long query(int x, int v, int l, int r) {
        long long res = t[v].at(x);
        if (l == r) return res;
        int mid = (l + r) / 2;
        return min(res, x <= mid ? query(x, 2*v, l, mid) : query(x, 2*v+1, mid+1, r));
    }
    void add(ll k, ll m)  { add({k, m}, 1, 0, n - 1); }
    ll query(int x)       { return query(x, 1, 0, n - 1); }
};
