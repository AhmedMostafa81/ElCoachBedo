struct SegTree {
    int n;
    vector<long long> t;
    SegTree(const vector<long long>& a) : n(a.size()), t(2 * n) {
        copy(a.begin(), a.end(), t.begin() + n);
        for (int i = n - 1; i > 0; i--) t[i] = min(t[2*i], t[2*i+1]);
    }
    void set(int i, long long v) {
        for (t[i += n] = v; i >>= 1;) t[i] = min(t[2*i], t[2*i+1]);
    }
    long long get(int l, int r) {  // [l, r), 0-indexed
        long long s = LLONG_MAX;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) s = min(s, t[l++]);
            if (r & 1) s = min(s, t[--r]);
        }
        return s;
    }
};
