// r in [0, m), m > 0. Overflow-free for all ll a, m.
ll norm(ll a, ll m) { ll r = a % m; return r < 0 ? r + m : r; }

// Requires b >= 0 (or a%b C++ semantics you accept). Internally __int128
// so it's safe for |a|, |b| <= LLONG_MAX without intermediate overflow.
ll ex_gcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll d = ex_gcd(b, a % b, x1, y1);
    x = y1;
    y = (ll)((__int128)x1 - (__int128)y1 * (a / b));  // exact; true |y| fits ll
    return d;
}

// Requires m >= 1, gcd(a, m) == 1.
ll mod_inv(ll a, ll m) {
    ll x, y;
    ll g = ex_gcd(norm(a, m), m, x, y);
    assert(g == 1);
    (void)g;
    return norm(x, m);
}

struct Congruence {
    ll a, m;
};


// Coprime. Requires all c.m > 0 and prod(c.m) <= LLONG_MAX.
ll crt(vector<Congruence> const& cs) {
    __int128 M = 1;
    for (auto const& c : cs) { assert(c.m > 0); M *= c.m; }
    assert(M <= (__int128)LLONG_MAX);
    __int128 sol = 0;
    for (auto const& c : cs) {
        ll a   = norm(c.a, c.m);
        ll Mi  = (ll)(M / c.m);
        ll inv = mod_inv(Mi, c.m);
        sol = (sol + (__int128)a * Mi % M * inv) % M;
    }
    return (ll)sol;
}

// Generalized. Requires all c.m > 0, running lcm <= LLONG_MAX.
// Returns {sol, lcm} with sol in [0, lcm); {0,0} means no solution.
pair<ll,ll> merge(ll a1, ll m1, ll a2, ll m2) {
    ll x, y;
    ll g = ex_gcd(m1, m2, x, y);
    if ((a2 - a1) % g != 0) return {0, 0};
    ll m2g = m2 / g;                                    // >= 1
    __int128 t = (__int128)((a2 - a1) / g) * x % m2g;   // exact since g | (a2-a1)
    t = (t % m2g + m2g) % m2g;
    __int128 lcm = (__int128)m1 / g * m2;
    assert(lcm <= (__int128)LLONG_MAX);
    __int128 res = a1 + (__int128)m1 * t % lcm;
    res = (res % lcm + lcm) % lcm;
    return {(ll)res, (ll)lcm};
}

pair<ll,ll> crt_general(vector<Congruence> const& cs) {
    if (cs.empty()) return {0, 1};
    assert(cs[0].m > 0);
    ll a = norm(cs[0].a, cs[0].m), m = cs[0].m;
    for (size_t i = 1; i < cs.size(); i++) {
        assert(cs[i].m > 0);
        auto [ra, rm] = merge(a, m, norm(cs[i].a, cs[i].m), cs[i].m);
        if (rm == 0) return {0, 0};
        a = ra; m = rm;
    }
    return {a, m};
}
