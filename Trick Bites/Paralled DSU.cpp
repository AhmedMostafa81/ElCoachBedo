// Balloons: n balloons, m constraints (i1, j1, i2, j2) meaning colors[i1..j1] == colors[i2..j2].
// Find the max number of distinct colors. (n, m <= 1e5)

#include <bits/stdc++.h>
const int N = 1e5, LG = 18;
struct DSU {
    int p[N];
    DSU() {
        for (int i=0; i<N; ++i) p[i] = i;
    }
    int get(int a) {
        while (p[a] != a) a = p[a] = p[p[a]];
        return a;
    }
    void connect(int a, int b) {
        a = get(a);
        b = get(b);
        p[b] = a;
    }
};
static DSU dsu[LG];
signed main() {
    std::ios_base::sync_with_stdio(false); std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    while (m--) {
        int l1, r1, l2, r2;
        std::cin >> l1 >> r1 >> l2 >> r2;
        int k = r1 - l1 + 1;
        --l1, --l2;
        for (int j=0; j<LG; ++j)
            if (k&(1<<j)) {
                dsu[j].connect(l1, l2);
                l1 += 1<<j;
                l2 += 1<<j;
            }
    }
    for (int j=LG-1; j; --j)
        for (int i=0; i+(1<<j)<=n; ++i) {
            int p = dsu[j].get(i);
            dsu[j-1].connect(i, p);
            dsu[j-1].connect(i+(1<<(j-1)), p+(1<<(j-1)));
        }
    int ans{};
    for (int i=0; i<n; ++i)
        ans += i == dsu[0].get(i);
    std::cout << ans << '\n';
}
