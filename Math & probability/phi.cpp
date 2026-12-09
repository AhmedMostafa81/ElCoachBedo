// phi(n) = number of integers from 1 to n coprime with n
// ord(a) % n = smallest positive integer k such that a^k = 1 (mod n) (exists iff gcd(a, n) = 1)
// if n is prime p: ord(a) must be a divisor of p-1 (this comes from fermats little theorem)
// if mod is prime: the number of a such that ord(a) = d (mod p) (d divides (p-1)) is phi(d) 

// COMPLEIXTY : O(Sqrt(n))
int phi(int n) {
    int result = n;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0)
                n /= i;
            result -= result / i;
        }
    }
    if (n > 1)
        result -= result / n;
    return result;
}
// COMPLEXITY : same as sieve n log log n
void phi_1_to_n(int n) {
    vector<int> phi(n + 1);
    for (int i = 0; i <= n; i++)
        phi[i] = i;

    for (int i = 2; i <= n; i++) {
        if (phi[i] == i) {
            for (int j = i; j <= n; j += i)
                phi[j] -= phi[j] / i;
        }
    }
}
