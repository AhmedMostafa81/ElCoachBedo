// sum over all subarrays for max - min
#include <bits/stdc++.h>
using ll = long long;
using ld = long double;
using namespace std;
vector<int> nextGreater(int n, int a[]) {
    stack<int> s;
    vector<int> ans(n, n);
    for (int i=0; i<n; ++i) {
        while (s.size() && a[i] > a[s.top()]) {
            ans[s.top()] = i;
            s.pop();
        }
        s.push(i);
    }
    return ans;
}
vector<int> lastGreater(int n, int a[]) {
    stack<int> s;
    vector<int> ans(n, -1);
    for (int i=n-1; ~i; --i) {
        while (s.size() && a[i] >= a[s.top()]) {
            ans[s.top()] = i;
            s.pop();
        }
        s.push(i);
    }
    return ans;
}
void go() {
    int n;
    cin >> n;
    int a[n], b[n];
    for (int i=0; i<n; ++i)
        cin >> a[i], b[i] = -a[i];
    auto nextMx = nextGreater(n, a);
    auto lastMx = lastGreater(n, a);
    auto nextMn = nextGreater(n, b);
    auto lastMn = lastGreater(n, b);

    for (int i=0; i<n; ++i) {
        nextMn[i] -= i;
        nextMx[i] -= i;
        lastMn[i] = i - lastMn[i];
        lastMx[i] = i - lastMx[i];
    }

    ll ans{};
    for (int i=0; i<n; ++i)
        ans += (ll) a[i] * ((ll) nextMx[i] * lastMx[i] - (ll) nextMn[i] * lastMn[i]);
    cout << ans << '\n';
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
