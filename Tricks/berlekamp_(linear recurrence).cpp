#include <bits/stdc++.h>

using namespace std;


using ll = long long;
using ld = long double;

// MOD MUST BE PRIME
const int MOD=1e9+7;

ll modpow(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = (__int128)r * a % MOD;
        a = (__int128)a * a % MOD;
        e >>= 1;
    }
    return r;
}

ll modinv(ll a) {
    return modpow(a, MOD - 2);   // MOD must be prime
}

// BLACKBOX 1: recover recurrence
// Returns c of size L+1.
// For i >= L: a[i] = c[1]*a[i-1] + ... + c[L]*a[i-L]
// a must be of size at least 2L
vector<ll> berlekamp_massey(const vector<ll>& a) {
    int n = (int)a.size();
    vector<ll> C(n + 1), B(n + 1);
    C[0] = B[0] = 1;

    int L = 0, m = 1;
    ll b = 1;

    for (int i = 0; i < n; i++) {
        ll d = 0;
        for (int j = 0; j <= L; j++) {
            d = (d + (__int128)C[j] * a[i - j]) % MOD;
        }

        if (d == 0) {
            ++m;
            continue;
        }

        vector<ll> T = C;
        ll coef = (__int128)d * modinv(b) % MOD;

        for (int j = m; j <= n; j++) {
            C[j] = (C[j] - (__int128)coef * B[j - m] % MOD + MOD) % MOD;
        }

        if (2 * L <= i) {
            L = i + 1 - L;
            B = T;
            b = d;
            m = 1;
        } else {
            ++m;
        }
    }

    vector<ll> c(L + 1);
    for (int j = 1; j <= L; j++) {
        c[j] = (MOD - C[j]) % MOD;
    }
    return c;
}

// BLACKBOX 2: Kitamasa polynomial multiplication modulo characteristic poly
vector<ll> poly_mul_mod(const vector<ll>& p, const vector<ll>& q,
                        const vector<ll>& c) {
    int d = (int)c.size() - 1;   // recurrence order
    vector<ll> prod(2 * d - 1, 0);

    for (int i = 0; i < d; i++) {
        if (p[i] == 0) continue;
        for (int j = 0; j < d; j++) {
            prod[i + j] = (prod[i + j] + (__int128)p[i] * q[j]) % MOD;
        }
    }

    for (int t = 2 * d - 2; t >= d; t--) {
        ll val = prod[t];
        if (val == 0) continue;
        for (int j = 1; j <= d; j++) {
            prod[t - j] = (prod[t - j] + (__int128)val * c[j]) % MOD;
        }
    }

    prod.resize(d);
    return prod;
}

// BLACKBOX 3: k-th term, k can be up to 1e18 (COMPLEXITY : D^2 * log2(K),where D is the size of the array C returned from berley)
// K is 0 based

ll kth_term(const vector<ll>& a, const vector<ll>& c, long long k) {
    int d = (int)c.size() - 1;

    if (d == 0) return 0;                  // all-zero sequence
    if (k < (long long)a.size()) return a[k] % MOD;

    vector<ll> pol(d, 0), e(d, 0);
    pol[0] = 1;

    if (d == 1) e[0] = c[1];
    else e[1] = 1;

    for (; k; k >>= 1) {
        if (k & 1) pol = poly_mul_mod(pol, e, c);
        e = poly_mul_mod(e, e, c);
    }

    ll res = 0;
    for (int i = 0; i < d; i++) {
        res = (res + (__int128)pol[i] * a[i]) % MOD;
    }
    return res;
}

