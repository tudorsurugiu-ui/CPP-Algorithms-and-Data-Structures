/*
 * Problem: Moderate number (Bac Toamna 2024, S3.1)
 * Source:  https://zecelainfo.ro/problems/bac-toamna-2024-3-1
 *
 * Summary: A number n is "moderate" if it is the product of two
 *          consecutive primes (e.g. 35 = 5 * 7). The function moderat(n)
 *          returns 1 if n is moderate and 0 otherwise.
 *
 * Idea:    Find the smallest divisor p of n (it is automatically prime),
 *          then q = n / p. n is moderate only if q is prime, p != q, and
 *          there is no prime strictly between p and q.
 *
 * Time:    O(sqrt(n)) to find p, plus O((q - p) * sqrt(q)) for the primes in between
 * Space:   O(1)
 */

#include <iostream>
using namespace std;

bool isPrime(int n) {
    if (n == 0 || n == 1 || (n % 2 == 0 && n != 2))
        return false;
    for (int i = 3; i * i <= n; i = i + 2)
        if (n % i == 0)
            return false;
    return true;
}

void splitIntoFactors(int n, int &p, int &q) {
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            p = i;
            break;
        }
    }
    q = n / p;
}

bool areConsecutivePrimes(int p, int q) {
    for (int i = p + 1; i <= q - 1; i++)
        if (isPrime(i))
            return false;
    return true;
}

int moderat(int n) {
    if (n < 4 || isPrime(n))
        return 0;
    int p, q;
    splitIntoFactors(n, p, q);
    if (!isPrime(q))
        return 0;
    if (p == q)
        return 0;
    if (areConsecutivePrimes(p, q))
        return 1;
    return 0;
}

int main() {
    int n;
    cin >> n;
    cout << moderat(n);
    return 0;
}
