void dfs(int u) {
    sz[u] = 1;
    for (auto& v:adj[u]) {
        dfs(v);
        sz[u] += sz[v];
    }
    dp[u][1] = val[u];
    int amnt = 0;
    for (int i=(int)adj[u].size(); i>=0; i--) {
        for (int j=0; j<=sz[u]; j++) {
            if (i == (int)adj[u].size()) {
                knap[i][j] = (j == 0 ? 0:-1e15);
                continue;
            }
            knap[i][j] = knap[i+1][j];
            int v = adj[u][i];
            // if v == p continue here
            for (int k=min(sz[v], j); k>=1 && amnt >= j - k; k--) {
                knap[i][j] = max(knap[i][j], knap[i+1][j-k] + dp[v][k]);
            }
        }
        if(i != (int)adj[u].size()){
            amnt += sz[adj[u][i]];
        }
    }
    for (int i=2; i<=sz[u]; i++) {
        dp[u][i] = val[u] + knap[0][i-1];
    }
}
