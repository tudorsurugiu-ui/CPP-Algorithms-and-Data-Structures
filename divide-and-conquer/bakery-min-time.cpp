/*
 * Problem: Bakery - minimum baking time
 * Source:  https://zecelainfo.ro/problems/cb-brutaria-timp-minim-de-coacere
 *
 * Summary: n ovens work in parallel; oven i bakes one tray every t[i]
 *          minutes. Find the minimum time T after which all ovens together
 *          have baked at least M trays.
 *
 * Idea:    Binary search on the answer. In T minutes, oven i bakes T / t[i]
 *          trays, so we can check any T in O(n). If T is enough, any larger
 *          time is also enough (the answers look like NO...NO YES...YES),
 *          so we binary search for the first YES in [1, M * max(t)].
 *
 * Time:    O(n * log(M * max t))  - about 44 checks of O(n) each
 * Space:   O(n)                   - the array of baking times
 */

#include <iostream>
using namespace std;

int readOvens(int n, int t[]) {
    int slowest = 0;
    for (int i = 1; i <= n; i++) {
        cin >> t[i];
        if (slowest < t[i])
            slowest = t[i];
    }
    return slowest;
}

bool isEnough(long long T, int n, int t[], long long M) {
    long long trays = 0;
    for (int i = 1; i <= n; i++) {
        trays = trays + T / t[i];
        if (trays >= M) return true;
    }
    return false;
}

int main() {
    int n, t[10005];
    long long M;
    cin >> n >> M;
    long long slowest = readOvens(n, t);
    long long left = 1, right = M * slowest, mid;
    while (left < right) {
        mid = (left + right) / 2;
        if (isEnough(mid, n, t, M))
            right = mid;
        else
            left = mid + 1;
    }
    cout << left;
    return 0;
}
