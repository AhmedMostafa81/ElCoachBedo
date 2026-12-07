// Simplex: maximize c^T x  subject to  A x <= b,  x >= 0
// solve(x) returns the optimum and fills x.
//   returns -inf if infeasible, +inf if unbounded.
// Minimize? pass -c and negate the result.   a.x >= v?  pass -a, -v.   a.x == v?  add both a.x <= v and -a.x <= -v.
// Uses doubles: only for real-valued answers. Worst case exponential, fast in practice.
#include <bits/stdc++.h>
using namespace std;

typedef double T;
typedef vector<T> vd;
typedef vector<vd> vvd;
typedef vector<int> vi;

const T eps = 1e-9, INF = numeric_limits<T>::infinity();

struct LPSolver {
    int m, n;
    vi N, B;
    vvd D;

    LPSolver(const vvd &A, const vd &b, const vd &c)
        : m(b.size()), n(c.size()), N(n + 1), B(m), D(m + 2, vd(n + 2)) {
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) D[i][j] = A[i][j];
        for (int i = 0; i < m; i++) {
            B[i] = n + i;
            D[i][n] = -1;
            D[i][n + 1] = b[i];
        }
        for (int j = 0; j < n; j++) {
            N[j] = j;
            D[m][j] = -c[j];
        }
        N[n] = -1;
        D[m + 1][n] = 1;
    }

    // Bland-style tie break: smaller value first, then smaller variable index
    void pick(int &s, int j, const vd &row) {
        if (s == -1 || make_pair(row[j], N[j]) < make_pair(row[s], N[s])) s = j;
    }

    void pivot(int r, int s) {
        T inv = 1 / D[r][s];
        for (int i = 0; i < m + 2; i++)
            if (i != r && fabs(D[i][s]) > eps) {
                T f = D[i][s] * inv;
                for (int j = 0; j < n + 2; j++) D[i][j] -= D[r][j] * f;
                D[i][s] = D[r][s] * f;
            }
        for (int j = 0; j < n + 2; j++)
            if (j != s) D[r][j] *= inv;
        for (int i = 0; i < m + 2; i++)
            if (i != r) D[i][s] *= -inv;
        D[r][s] = inv;
        swap(B[r], N[s]);
    }

    // phase 1 = real objective, phase 2 = auxiliary objective used to find a feasible start
    bool run(int phase) {
        int x = m + phase - 1;
        for (;;) {
            int s = -1;
            for (int j = 0; j <= n; j++)
                if (N[j] != -phase) pick(s, j, D[x]);
            if (D[x][s] >= -eps) return true;  // optimal
            int r = -1;
            for (int i = 0; i < m; i++) {
                if (D[i][s] <= eps) continue;
                if (r == -1 || make_pair(D[i][n + 1] / D[i][s], B[i]) <
                                   make_pair(D[r][n + 1] / D[r][s], B[r]))
                    r = i;
            }
            if (r == -1) return false;  // unbounded
            pivot(r, s);
        }
    }

    T solve(vd &x) {
        int r = 0;
        for (int i = 1; i < m; i++)
            if (D[i][n + 1] < D[r][n + 1]) r = i;
        if (D[r][n + 1] < -eps) {  // origin infeasible: find a feasible vertex first
            pivot(r, n);
            if (!run(2) || D[m + 1][n + 1] < -eps) return -INF;
            for (int i = 0; i < m; i++)
                if (B[i] == -1) {
                    int s = 0;
                    for (int j = 1; j <= n; j++) pick(s, j, D[i]);
                    pivot(i, s);
                }
        }
        bool ok = run(1);
        x = vd(n);
        for (int i = 0; i < m; i++)
            if (B[i] < n) x[B[i]] = D[i][n + 1];
        return ok ? D[m][n + 1] : INF;
    }
};

int main() {
    // max 3x + 2y   s.t.  x + y <= 4,  x + 3y <= 6,  x <= 3   -> 11 at (3, 1)
    vvd A = {{1, 1}, {1, 3}, {1, 0}};
    vd b = {4, 6, 3}, c = {3, 2}, x;
    LPSolver lp(A, b, c);
    T val = lp.solve(x);
    printf("%.6f  x=%.6f y=%.6f\n", val, x[0], x[1]);
}
