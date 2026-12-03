/*
 * Problem: Maximum Subarray Sum - start and end positions
 * Source:  https://zecelainfo.ro/problems/capetele-secventei-cu-suma-maxima
 *
 * Summary: Given n integers, print the start and end positions (1-indexed)
 *          of the contiguous subarray with the maximum sum. If several
 *          subarrays have the same maximum sum, print the first one found.
 *
 * Idea:    Kadane's algorithm. `sum` is the best sum of a subarray ending
 *          at the current position. If `sum` becomes negative, it can only
 *          hurt what comes next, so we restart from the current element and
 *          remember where the new subarray starts. Every time `sum` beats
 *          the best sum so far, we save the current start and end positions.
 *          Numbers are processed while reading, so no array is needed.
 *
 * Time:    O(n)  - one pass through the numbers
 * Space:   O(1)  - only a few variables, no array
*/

#include <iostream>
using namespace std;

void TheFirstAndLastPosition(int n) {
    long long x;
    cin >> x;
    long long smax = x, sum = x;
    int first_pos = 1, last_pos = 1, cur_pos = 1;
    for (int i = 2; i <= n; i++) {
        cin >> x;
        if (sum < 0) {
            sum = x;
            cur_pos = i;
        } else {
            sum = sum + x;
        }
        if (sum > smax) {
            smax = sum;
            first_pos = cur_pos;
            last_pos = i;
        }
    }
    cout << first_pos << " " << last_pos;
}

int main() {
    int n;
    cin >> n;
    TheFirstAndLastPosition(n);
    return 0;
}
