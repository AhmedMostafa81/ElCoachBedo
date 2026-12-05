const int INF = 2;

// Finds solution for a linear system of equations mod p (p is prime)
// Complexity: O(min(n, m) * n * m + min(n, m) * log(p))
// Returns:
//   0   -> No solution (0 total solutions)
//   1   -> Unique solution in ans (freeVariableCnt == 0; 1 total solution)
//   INF -> Multiple solutions (one valid sample in ans; freeVariableCnt > 0)
// Total solutions mod p (when consistent): fastPow(p, freeVariableCnt, p)
// Be careful of large modulos (> 1e9+7), because they may overflow, so cast to __int128 accordingly
int freeVariableCnt = 0;

ll fastPow(ll b, ll p, ll mod){
    if(p == 0) return 1;
    ll res = fastPow(b, p/2, mod);
    return ((res*res)%mod * ((p&1) ? b%mod:1))%mod;
}
// DO NOT CALL WITH EMPTY a
int gauss_mod(vector<vector<long long>> a, vector<long long>& ans, long long mod) {
    int n = (int)a.size();
    int m = (int)a[0].size() - 1;
    freeVariableCnt = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= m; ++j) {
            a[i][j] = (a[i][j] % mod + mod) % mod;
        }
    }

    vector<int> where(m, -1);
    for (int col = 0, row = 0; col < m && row < n; ++col) {
        int sel = -1;
        for (int i = row; i < n; ++i) {
            if (a[i][col] != 0) {
                sel = i;
                break;
            }
        }
        if (sel == -1) {
            continue;
        }
        swap(a[sel], a[row]);
        where[col] = row;

        long long inv_pivot = fastPow(a[row][col], mod - 2, mod);
        for (int j = col; j <= m; ++j) {
            a[row][j] = a[row][j] * inv_pivot % mod;
        }

        for (int i = 0; i < n; ++i) {
            if (i != row && a[i][col] != 0) {
                long long factor = a[i][col];
                for (int j = col; j <= m; ++j) {
                    long long prod = factor * a[row][j] % mod;
                    long long val = a[i][j] - prod;
                    if (val < 0) val += mod;
                    a[i][j] = val;
                }
            }
        }
        ++row;
    }

    ans.assign(m, 0);
    for (int i = 0; i < m; ++i) {
        if (where[i] != -1) {
            ans[i] = a[where[i]][m];
        }
    }

    for (int i = 0; i < n; ++i) {
        long long sum = 0;
        for (int j = 0; j < m; ++j) {
            sum = (sum + ans[j] * a[i][j] % mod);
        }
        if (sum != a[i][m]) {
            freeVariableCnt = 0;
            return 0;
        }
    }

    for (int i = 0; i < m; ++i) {
        if (where[i] == -1) {
            freeVariableCnt++;
        }
    }
    return (freeVariableCnt > 0) ? INF : 1;
}


// To get mod 2 with 32 times faster replace the above part with this

int gauss (vector < bitset<N> > a, int n, int m, bitset<N> & ans) {
    vector<int> where (m, -1);
    for (int col=0, row=0; col<m && row<n; ++col) {
        for (int i=row; i<n; ++i)
            if (a[i][col]) {
                swap (a[i], a[row]);
                break;
            }
        if (! a[row][col])
            continue;
        where[col] = row;

        for (int i=0; i<n; ++i)
            if (i != row && a[i][col])
                a[i] ^= a[row];
        ++row;
    }
        // The rest of implementation is the same as above
}
