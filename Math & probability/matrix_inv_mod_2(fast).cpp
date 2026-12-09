constexpr int MAXN = (1 << 12); // Set >= max n

// Complexity: O(N^3/w)
// Returns {ok, inverse}. ok == false if matrix is singular over GF(2).
pair<bool, vector<bitset<MAXN>>> inv_mod2(int n, vector<bitset<MAXN>> a) {
    vector<bitset<MAXN>> inv(n);
    for (int i = 0; i < n; ++i) inv[i][i] = 1;

    for (int col = 0; col < n; ++col) {
        int piv = -1;
        for (int row = col; row < n; ++row) {
            if (a[row][col]) {
                piv = row;
                break;
            }
        }
        if (piv == -1) return {false, {}};
        swap(a[col], a[piv]);
        swap(inv[col], inv[piv]);

        for (int row = 0; row < n; ++row) {
            if (row != col && a[row][col]) {
                a[row] ^= a[col];
                inv[row] ^= inv[col];
            }
        }
    }
    return {true, inv};
}
