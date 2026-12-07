// Worst case: O(F . V . E)
// Typical: O(F . E)
const ll inf = 1e16;
struct Edge {
    int to;
    ll cost, cap, flow;
    int backEdge;
};
struct MCMF {
    int s, t, n;
    std::vector<vector<Edge>> g;
    MCMF(int n, int s, int t) : s(s), t(t), n(n+1), g(n+1) {}
    void add_edge(int u, int v, ll cap, ll cost) {
        Edge e1 = { v, cost, cap, 0, (int)g[v].size() };
        Edge e2 = { u, -cost, 0, 0, (int)g[u].size() };
        g[u].push_back(e1); g[v].push_back(e2);
    }
    pair<ll, ll> min_cost_max_flow(ll k=inf) {
        ll flow = 0, cost = 0;
        vector<int> state(n), from(n), from_edge(n);
        vector<ll> d(n);
        deque<int> q;
        while (true) {
            for (int i = 0; i < n; i++)
                state[i] = 2, d[i] = inf, from[i] = -1;
            state[s] = 1; q.clear(); q.push_back(s); d[s] = 0;
            while (!q.empty()) {
                int v = q.front(); q.pop_front(); state[v] = 0;
                for (int i = 0; i < (int) g[v].size(); i++) {
                    const Edge &e = g[v][i];
                    if (e.flow >= e.cap || d[e.to] <= d[v] + e.cost)
                        continue;
                    int to = e.to; d[to] = d[v] + e.cost;
                    from[to] = v; from_edge[to] = i;
                    if (state[to] == 1) continue;
                    if (!state[to] || (!q.empty() && d[q.front()] > d[to]))
                        q.push_front(to);
                    else q.push_back(to);
                    state[to] = 1;
                }
            }
            if (d[t] == inf) break;
            ll it = t, add_flow = k, add_cost = 0;
            while (it != s) {
                add_flow = min(add_flow,
                              g[from[it]][from_edge[it]].cap
                              - g[from[it]][from_edge[it]].flow);
                add_cost += g[from[it]][from_edge[it]].cost;
                it = from[it];
            }
            if (!add_flow) break;
            k -= add_flow;
            flow += add_flow;
            cost += add_flow * add_cost;
            it = t;
            while (it != s) {
                g[from[it]][from_edge[it]].flow += add_flow;
                g[it][g[from[it]][from_edge[it]].backEdge].flow -= add_flow;
                it = from[it];
            }
        }
        return {cost,flow};
    }

    // Original edges that carry positive flow (call after min_cost_max_flow).
    // Each tuple = {from, to, used_flow, cost}. Parallel edges are listed separately.
    // Reverse edges have cap == 0, so the cap > 0 check skips them.
    vector<tuple<int, int, ll, ll>> get_used_edges() const {
        vector<tuple<int, int, ll, ll>> res;
        for (int v = 0; v < n; v++)
            for (const Edge &e : g[v])
                if (e.cap > 0 && e.flow > 0)
                    res.emplace_back(v, e.to, e.flow, e.cost);
        return res;
    }
};

// ===== OPTIONAL: Dinic max flow. Append after MCMF; min cost does NOT need it. =====
// Ignores costs, so the flow it leaves behind is NOT min-cost.
// It modifies the flows inside mf, so if you also want min cost, run it on a copy:
//     MCMF c = mf;  ll F = dinic(c);   // mf is untouched
// Min cut afterwards: S = nodes reachable from s using edges with cap - flow > 0.
// O(V^2 . E) worst case, usually far faster than SPFA-based augmenting.
ll dinic(MCMF &mf) {
    int n = mf.n, s = mf.s, t = mf.t;
    vector<int> level(n), ptr(n);
    auto bfs = [&]() {
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        queue<int> q; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (const Edge &e : mf.g[v])
                if (e.cap - e.flow > 0 && level[e.to] == -1) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
        }
        return level[t] != -1;
    };
    auto dfs = [&](auto &&self, int v, ll pushed) -> ll {
        if (v == t || pushed == 0) return pushed;
        for (int &i = ptr[v]; i < (int)mf.g[v].size(); i++) {
            Edge &e = mf.g[v][i];
            if (level[e.to] != level[v] + 1 || e.cap - e.flow <= 0) continue;
            ll tr = self(self, e.to, min(pushed, e.cap - e.flow));
            if (tr == 0) continue;
            e.flow += tr;
            mf.g[e.to][e.backEdge].flow -= tr;
            return tr;
        }
        return 0;
    };
    ll f = 0;
    while (bfs()) {
        fill(ptr.begin(), ptr.end(), 0);
        while (ll p = dfs(dfs, s, LLONG_MAX)) f += p;
    }
    return f;
}
