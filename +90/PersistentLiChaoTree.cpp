// Persistent Li Chao tree: MIN of lines at integer x in [L, R]. Needs ll.
//
// USE:
//   PersistentLiChao T(L, R);                 // domain of x
//   int v1 = T.addLine(0, m, b);              // 0 = empty version
//   int v2 = T.addLine(v1, m2, b2);           // v1 stays unchanged
//   int v3 = T.addSegment(v1, ql, qr, m, b);  // line only on [ql, qr]
//   T.query(v2, x);                           // INF if no line covers x
//
// MAX:
//   insert with (-m, -b), answer = -T.query(v, x)
//
// m*x+b must fit in ll for all x in [L, R]
ll INF = LLONG_MAX;

struct PersistentLiChao {
    struct Line {
        ll m = 0, b = INF;
        ll operator()(ll x) { return m * x + b; }
    };
    struct Node { Line f; int l = 0, r = 0; };

    ll L, R;
    vector<Node> t;

    // reserve = expected number of nodes (optional)
    PersistentLiChao(ll L, ll R, int reserve = 0) : L(L), R(R) {
        t.reserve(reserve + 1);
        t.emplace_back();               // node 0 = null
    }

    // line on the whole domain, returns new version, O(log C)
    int addLine(int root, ll m, ll b) { return add(root, L, R, {m, b}); }

    // line only on [ql, qr], returns new version, O(log^2 C)
    int addSegment(int root, ll ql, ll qr, ll m, ll b) {
        return seg(root, L, R, ql, qr, {m, b});
    }

    // min at x in version u, O(log C)
    ll query(int u, ll x) {
        ll res = INF, l = L, r = R;
        while (u) {
            res = min(res, t[u].f(x));
            ll mid = l + ((r - l) >> 1);
            if (x <= mid) u = t[u].l, r = mid;
            else          u = t[u].r, l = mid + 1;
        }
        return res;
    }

    // ---- internal ----
    int clone(int p) {
        Node n = t[p];                  // copy first: push_back may reallocate
        t.push_back(n);
        return t.size() - 1;
    }

    int add(int p, ll l, ll r, Line f) {
        int u = clone(p);
        ll mid = l + ((r - l) >> 1);
        if (f(mid) < t[u].f(mid)) swap(f, t[u].f);  // keep winner at mid
        if (l == r) return u;
        if (f(l) < t[u].f(l)) {         // loser can still win on the left
            int c = add(t[u].l, l, mid, f);
            t[u].l = c;
        } else if (f(r) < t[u].f(r)) {  // or on the right
            int c = add(t[u].r, mid + 1, r, f);
            t[u].r = c;
        }
        return u;
    }

    int seg(int p, ll l, ll r, ll ql, ll qr, Line f) {
        if (qr < l || r < ql) return p;             // outside: reuse old node
        if (ql <= l && r <= qr) return add(p, l, r, f);
        int u = clone(p);
        ll mid = l + ((r - l) >> 1);
        int a = seg(t[u].l, l, mid, ql, qr, f);
        t[u].l = a;
        int b = seg(t[u].r, mid + 1, r, ql, qr, f);
        t[u].r = b;
        return u;
    }
};
