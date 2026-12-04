// Parallel Binary Search
// Wall of n heights h[i]; each query (l, r, w): max height of a width-w painting inside [l, r]
// = max over windows of size w in [l, r] of the window minimum. (n, m <= 1e5)
// Idea: sort heights descending, binary search per query on "how many top elements are enabled";
// all queries are advanced together, sweeping the enabled prefix and a segment tree of longest run of 1s.
#include <bits/stdc++.h>
const int inf = -1e9, N = 1e5;
struct SegmentTree {
    struct Node {
        long long ans{}, sum{}, l{}, r{};
        Node(long long x=0) {
            sum = x;
            ans = std::max(x, 0ll);
            l = ans;
            r = ans;
        }
        void change(long long x) {
            sum = x;
            ans = std::max(x, 0ll);
            l = ans;
            r = ans;
        }
    };
    int tree_size;
    std::vector<Node> seg_data;

    explicit SegmentTree(int n) {
        tree_size = 1;
        while (tree_size < n) tree_size *= 2;
        seg_data.assign(2 * tree_size, Node(inf));
    }

    static Node merge(const Node &lf, const Node & ri) {
        Node ans = Node();
        ans.ans = std::max(lf.ans, ri.ans);
        ans.ans = std::max(ans.ans, lf.r + ri.l);
        ans.sum = lf.sum + ri.sum;
        ans.l = std::max(lf.l, lf.sum + ri.l);
        ans.r = std::max(lf.r + ri.sum, ri.r);
        return ans;
    }

    Node get_range(int l, int r, int ni, int lx, int rx){
        if(lx >= l && rx <= r)
            return seg_data[ni];
        if(rx <= l || lx >= r)
            return Node(inf);

        int mid = (lx + rx) / 2;
        return merge(get_range(l, r, 2 * ni + 1, lx, mid), get_range(l, r, 2 * ni + 2, mid, rx));
    }
    long long get_range(int l, int r) {
        return get_range(l, r, 0, 0, tree_size).ans;
    }


    void set(int i, int v, int ni, int lx, int rx) {
        if(rx-lx==1) {
            seg_data[ni].change(v);
            return;
        }

        int mid = (lx + rx) / 2;
        if (i < mid) set(i, v, 2 * ni + 1, lx, mid);
        else set(i, v, 2 * ni + 2, mid, rx);

        seg_data[ni] = merge(seg_data[2 * ni + 1], seg_data[2*ni + 2]);
    }

    void set(int i, int v) {
        set(i, v, 0, 0, tree_size);
    }
};
int n, solved, c;
std::pair<int, int> v[N];
std::vector<int> queries[N];
struct Query {
    int s, e, w, l, r, m;
    Query() {
        std::cin >> s >> e >> w;
        --s;
        l = 0, r = n-2;
        m = (l+r)/2;
        queries[m].push_back(c++);
    }
};
void solve(Query q[]) {
    SegmentTree st(n);
    for (int i=0; i<n; ++i) {
        st.set(v[i].second, 1);
        for (auto j : queries[i]) {
            if (st.get_range(q[j].s, q[j].e) < q[j].w)
                q[j].l = q[j].m + 1;
            else
                q[j].r = q[j].m - 1;
            q[j].m = (q[j].l + q[j].r) / 2;
            if (q[j].l <= q[j].r)
                queries[q[j].m].push_back(j);
            else
                ++solved;
        }
        queries[i].clear();
    }
}
signed main() {
    std::ios_base::sync_with_stdio(false); std::cin.tie(nullptr);
    int m;
    std::cin >> n;
    for (int i=0; i<n; ++i)
        std::cin >> v[i].first, v[i].second = i;
    std::sort(v, v+n, std::greater());
    std::cin >> m;
    Query q[m];
    while (solved<m)
        solve(q);
    for (int i=0; i<m; ++i)
        std::cout << v[q[i].l].first << '\n';
}
