// Min operations (+1 / -1 on an element, elements stay >= 1) so that gcd(a) != 1.
// n <= 2e5, a_i <= 1e12.
// Idea: making everything even costs #odd, so ans <= n. Elements that move by >= 2 cost >= 2 each,
// hence at least half the elements move by <= 1 in the optimum, so the optimal prime divides
// a-1, a or a+1 of a random element. Sample T elements, try every prime factor of a-1, a, a+1.
#include <bits/stdc++.h>
std::mt19937_64 RNG(std::chrono::steady_clock::now().time_since_epoch().count());
const int T = 30, LIM = 1e6 + 5;
signed main() {
    std::ios_base::sync_with_stdio(false); std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto &x : a)
        std::cin >> x;
    long long ans{};
    for (int i=0; i<n; ++i)
        ans += a[i]&1;

    // primes up to 1e6 are enough to factorize anything <= 1e12 + 1
    std::vector<int> primes;
    std::vector<bool> comp(LIM);
    for (int i=2; i<LIM; ++i) {
        if (comp[i]) continue;
        primes.push_back(i);
        for (long long j=1ll*i*i; j<LIM; j+=i) comp[j] = true;
    }

    std::set<long long> s;
    auto solve = [&](long long x) {
        if (!s.insert(x).second) return;
        long long sum{};
        for (int i=0; i<n && sum<ans; ++i)    // stop early once x can't beat ans
            sum += std::min(a[i]<x?x:a[i]%x, x-a[i]%x);
        ans = std::min(ans, sum);
    };
    auto prime_factorize = [&](long long x) {
        for (int p : primes) {
            if (1ll*p*p > x) break;
            if (x%p==0) {
                solve(p);
                while (x%p==0) x/=p;
            }
        }
        if (x > 1) solve(x);
    };

    std::vector<int> idx(n);
    std::iota(idx.begin(), idx.end(), 0);
    std::shuffle(idx.begin(), idx.end(), RNG);      // distinct random elements
    for (int k=0; k<std::min(T, n); ++k) {
        long long x = a[idx[k]];
        if (x > 1) prime_factorize(x-1);
        prime_factorize(x);
        prime_factorize(x+1);
    }
    std::cout << ans << '\n';
}
