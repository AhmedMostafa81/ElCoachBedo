const long long MOD = 998244353;

ll fastPow(ll b, ll p){
    if(p == 0) return 1;
    ll res = fastPow(b, p/2);
    return ((res*res)%MOD * ((p&1) ? b%MOD:1))%MOD;
}

// Complexity: O(N^3)
// Returns empty matrix if singular.
vector<vector<long long>> inv_mod(vector<vector<long long>> a) {
    int n = (int)a.size();
    vector<vector<long long>> inv(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) {
        inv[i][i] = 1 % MOD;
        for (int j = 0; j < n; ++j) {
            a[i][j] %= MOD;
            if (a[i][j] < 0) a[i][j] += MOD;
        }
    }

    for (int col = 0; col < n; ++col) {
        int piv = -1;
        for (int row = col; row < n; ++row) {
            if (a[row][col] != 0) {
                piv = row;
                break;
            }
        }
        if (piv == -1) return {};
        swap(a[col], a[piv]);
        swap(inv[col], inv[piv]);

        long long scale = fastPow(a[col][col], MOD - 2);
        for (int j = col; j < n; ++j) a[col][j] = a[col][j] * scale % MOD;
        for (int j = 0; j < n; ++j) inv[col][j] = inv[col][j] * scale % MOD;

        for (int row = 0; row < n; ++row) {
            if (row == col || a[row][col] == 0) continue;
            long long factor = a[row][col];
            for (int j = col; j < n; ++j) {
                a[row][j] = (a[row][j] - factor * a[col][j]) % MOD;
                if (a[row][j] < 0) a[row][j] += MOD;
            }
            for (int j = 0; j < n; ++j) {
                inv[row][j] = (inv[row][j] - factor * inv[col][j]) % MOD;
                if (inv[row][j] < 0) inv[row][j] += MOD;
            }
        }
    }
    return inv;
}


