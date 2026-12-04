// for all subsets (2^n - 1) calculate sum of length * gcd
#include <bits/stdc++.h>
using ll = long long;
using ld = long double;
using namespace std;
const int N = 1e6+1, mod = 1e9+7;
ll fp(ll b, int e) {
    if (e) return fp(b*b%mod, e>>1) * (e&1?b:1) % mod;
    return 1;
}
int f[N];
ll ans[N];
void go() {
    int n;
    cin >> n;
    while (n--) {
        int x;
        cin >> x;
        ++f[x];
    }
    ll sum{};
    for (int i=N-1; i; --i) {
        int count{};
        for (int j=i; j<N; j+=i)
            count += f[j];
        if (!count) continue;
        ans[i] = count * fp(2, count-1) % mod;
        for (int j=i+i; j<N; j+=i)
            ans[i] = (ans[i] + mod - ans[j]) % mod;
        sum = (sum + ans[i] * i) % mod;
    }
    cout << sum << '\n';
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc = 1;
    // cin >> tc;
    while (tc--){
        go();
    }
}
