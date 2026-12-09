// ============================================================================
//  CATALAN NUMBERS  --  formulas, code, and applications
// ============================================================================
//
//  Values (n = 0..):
//    1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796, 58786, 208012, 742900,
//    2674440, 9694845, 35357670, 129644790, 477638700, 1767263190, 6564120420
//  C_35 = 3116285494907301262 is the last one that fits in signed long long
//  (C_36 fits in unsigned long long only).
//
// ----------------------------------------------------------------------------
//  FORMULAS
// ----------------------------------------------------------------------------
//  1) Closed form        C_n = binom(2n, n) / (n + 1)
//  2) Subtraction form   C_n = binom(2n, n) - binom(2n, n + 1)
//  3) Convolution        C_0 = 1,  C_{n+1} = sum_{i=0..n} C_i * C_{n-i}      O(n^2)
//  4) Linear recurrence  C_{n+1} = C_n * 2(2n + 1) / (n + 2)                 O(n)
//  5) Generating func.   C(x) = (1 - sqrt(1 - 4x)) / (2x)
//  6) Asymptotic         C_n ~ 4^n / (n^{3/2} * sqrt(pi))
//
//  Why the convolution works ("first return" / "first split" decomposition):
//  fix the first element/pair, it splits the structure into a left part of
//  size i and a right part of size n-i, which are independent Catalan objects.
//
// ----------------------------------------------------------------------------
//  APPLICATIONS  (all are counted by C_n)
// ----------------------------------------------------------------------------
//   1. Balanced bracket sequences with n pairs of ()
//   2. Dyck paths: lattice paths (0,0)->(n,n) using steps right/up that never
//      go above the line y = x (equivalently 2n steps +-1 never below 0)
//   3. Binary trees (unlabeled shapes) with n nodes
//   4. Binary search trees on n distinct keys (n keys -> C_n different shapes)
//   5. Full binary trees (every node has 0 or 2 children) with n + 1 leaves
//      (= n internal nodes)
//   6. Ordered rooted trees (plane trees) with n + 1 nodes
//   7. Triangulations of a convex polygon with n + 2 sides
//   8. Ways to fully parenthesize a product of n + 1 factors
//      (matrix chain multiplication orderings)
//   9. Non-crossing handshakes / chords: pair up 2n points on a circle with
//      n non-crossing chords
//  10. Non-crossing partitions of the set {1..n}
//  11. Stack-sortable permutations of size n = permutations avoiding 231
//      (also 132, 213, 312, 123 and 321 avoiders, all counted by C_n)
//  12. Valid push/pop sequences of a stack with n pushes and n pops
//  13. Standard Young tableaux of shape 2 x n
//  14. Mountain ranges / ballot sequences: n up-steps and n down-steps that
//      never dip below the ground
//  15. Ways n people sitting around a table can shake hands with no crossing
//  16. Monotone paths in an n x n grid staying on one side of the diagonal
//  17. Sequences a_1..a_n with a_1 = 0 and 0 <= a_{i+1} <= a_i + 1
//  18. Number of ways to cut a convex (n+2)-gon into triangles
//      (same as 7), and ways to dissect a staircase shape into n rectangles
//
// ----------------------------------------------------------------------------
//  GENERALIZATIONS (reflection principle, very common in problems)
// ----------------------------------------------------------------------------
//  * Paths from (0,0) to (a,b), a >= b, steps R/U, never going above y = x:
//        binom(a+b, b) - binom(a+b, b-1)
//    (count all paths, subtract the ones that touch y = x+1; reflect the start
//     over that line to biject bad paths with paths to a different endpoint)
//  * Bracket sequences of length n that are a valid prefix (never negative)
//    and end at height h:   binom(n, (n+h)/2) - binom(n, (n+h)/2 + 1)
//  * Bracket sequence of 2n with a fixed prefix: DP over (position, balance),
//    or reflection if the prefix is empty.
//  * Narayana numbers N(n,k) = binom(n,k) * binom(n,k-1) / n :
//    Dyck paths of semilength n with exactly k peaks (sum over k = C_n)
//  * Motzkin / Schroder numbers: variants allowing flat / diagonal steps
//
// ----------------------------------------------------------------------------
//  TIPS
// ----------------------------------------------------------------------------
//  * If a problem asks for "number of ways" and the structure splits into
//    two independent halves around a root / first element -> think Catalan.
//  * With a modulus (prime p > 2n) use factorials + modular inverse.
//  * With a non-prime modulus use the O(n^2) DP, or factor binom via primes.
//  * Without a modulus use the exact version with __int128 or big integers.
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

const ll MOD = 1e9 + 7;   // must be prime for the factorial version
const int MAXN = 2000005; // need up to 2n

ll power(ll b, ll e, ll m = MOD) {
    ll r = 1; b %= m;
    for (; e > 0; e >>= 1, b = b * b % m)
        if (e & 1) r = r * b % m;
    return r;
}

// ---------- Version 1: factorials + inverse factorials, O(1) per query -------
ll fact[MAXN], inv_fact[MAXN];

void init_fact(int n) {            // call with n = 2 * (max Catalan index) + 1
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    inv_fact[n] = power(fact[n], MOD - 2);
    for (int i = n; i > 0; i--) inv_fact[i - 1] = inv_fact[i] * i % MOD;
}

ll nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
}

// C_n = binom(2n, n) - binom(2n, n+1)   (no modular inverse of n+1 needed)
ll catalan(int n) {
    if (n < 0) return 0;
    return ((nCr(2 * n, n) - nCr(2 * n, n + 1)) % MOD + MOD) % MOD;
}

// ---------- Version 2: O(n^2) DP, works with ANY modulus ---------------------
vector<ll> catalan_dp(int n, ll mod) {
    vector<ll> c(n + 1, 0);
    c[0] = 1 % mod;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < i; j++)
            c[i] = (c[i] + c[j] * c[i - 1 - j]) % mod;
    return c;
}

// ---------- Version 3: linear recurrence with modular inverses, O(n log) ----
vector<ll> catalan_linear(int n) {
    vector<ll> c(n + 1);
    c[0] = 1;
    for (int i = 0; i < n; i++)
        c[i + 1] = c[i] * (2 * (2 * i + 1) % MOD) % MOD * power(i + 2, MOD - 2) % MOD;
    return c;
}

// ---------- Version 4: exact values (no modulus), valid for n <= 35 ---------
// Uses C_{i+1} = C_i * 2(2i+1) / (i+2); the product stays exact because the
// division is always an integer. __int128 avoids intermediate overflow.
ull catalan_exact(int n) {
    __int128 c = 1;
    for (int i = 0; i < n; i++) c = c * 2 * (2 * i + 1) / (i + 2);
    return (ull)c;
}

// ---------- Reflection-principle helper --------------------------------------
// Number of monotone paths (0,0)->(a,b) with a >= b that never go above y = x.
// Requires init_fact(a + b) first.
ll ballot_paths(int a, int b) {
    if (b > a || b < 0) return 0;
    return ((nCr(a + b, b) - nCr(a + b, b - 1)) % MOD + MOD) % MOD;
}

// ---------- Narayana: Dyck paths of semilength n with exactly k peaks --------
// Requires init_fact(n) first.
ll narayana(int n, int k) {
    if (k < 1 || k > n) return 0;
    return nCr(n, k) * nCr(n, k - 1) % MOD * power(n, MOD - 2) % MOD;
}

// ---------- Example usage ----------------------------------------------------
/*
int main() {
    init_fact(2 * 1000000 + 1);
    cout << catalan(5) << "\n";            // 42
    cout << catalan(1000000) << "\n";
    cout << catalan_exact(19) << "\n";     // 1767263190
    cout << ballot_paths(5, 3) << "\n";
}
*/
