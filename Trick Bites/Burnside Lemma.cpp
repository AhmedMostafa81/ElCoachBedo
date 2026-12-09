// Burnside: #orbits = (1/|G|) * sum over g in G of fix(g)
// Free coloring with k colors: fix(g) = k^cycles(g)
// MOD prime, and |G| % MOD != 0
const long long MOD = 1e9 + 7;

long long pw(long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
long long inv(long long a) { return pw(a, MOD - 2); }

long long phi(long long n) {
    long long r = n;
    for (long long p = 2; p * p <= n; p++)
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            r -= r / p;
        }
    if (n > 1) r -= r / n;
    return r;
}

// sum_{i=0}^{n-1} k^gcd(i,n) = sum_{d|n} phi(d) * k^(n/d)
long long rotSum(long long n, long long k) {
    long long s = 0;
    for (long long d = 1; d * d <= n; d++) {
        if (n % d) continue;
        s = (s + phi(d) % MOD * pw(k, n / d)) % MOD;
        if (d != n / d)
            s = (s + phi(n / d) % MOD * pw(k, d)) % MOD;
    }
    return s;
}

// rotations only
long long necklace(long long n, long long k) {
    return rotSum(n, k) * inv(n) % MOD;
}

// rotations + reflections
long long bracelet(long long n, long long k) {
    long long s = rotSum(n, k);
    if (n & 1)
        s = (s + n % MOD * pw(k, (n + 1) / 2)) % MOD;
    else
        s = (s + (n / 2) % MOD * (pw(k, n / 2) + pw(k, n / 2 + 1))) % MOD;
    return s * inv(2 * n % MOD) % MOD;
}

// n x n grid, rotations by 0/90/180/270 (n <= 1e9)
long long grid(long long n, long long k) {
    long long c = n * n;
    long long s = pw(k, c) + pw(k, (c + 1) / 2) + 2 * pw(k, (c + 3) / 4);
    return s % MOD * inv(4) % MOD;
}

// cube faces, 24 rotations
long long cubeFaces(long long k) {
    long long s = pw(k, 6) + 3 * pw(k, 4) + 12 * pw(k, 3) + 8 * pw(k, 2);
    return s % MOD * inv(24) % MOD;
}

// any group given as explicit permutations (0-indexed)
long long burnside(const vector<vector<int>>& G, long long k) {
    long long s = 0;
    for (auto& p : G) {
        vector<bool> vis(p.size());
        int cyc = 0;
        for (int i = 0; i < (int)p.size(); i++) {
            if (vis[i]) continue;
            cyc++;
            for (int j = i; !vis[j]; j = p[j]) vis[j] = true;
        }
        s = (s + pw(k, cyc)) % MOD;
    }
    return s * inv(G.size()) % MOD;
}
