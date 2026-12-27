/*
 * Problem: Smallest "major odd" number in an interval (Bac Vara 2024, S3.1)
 * Source:  https://zecelainfo.ro/problems/bac-vara-2024-3-1
 *
 * Summary: A number is "major odd" if the sum of its odd proper divisors
 *          is strictly greater than the sum of its even proper divisors
 *          (proper = different from 1 and from the number itself).
 *          majImp(a, b) returns the smallest such number in [a, b], or 0.
 *
 * Idea:    For every number i in [a, b], add up its odd and even proper
 *          divisors and mark it in an array if it is major odd. Then
 *          return the first marked position (shifted back by a).
 *
 * Time:    O((b - a + 1) * b)  - each number is checked against all smaller divisors
 * Space:   O(b - a)            - one flag per number in the interval
 */

#include <iostream>
using namespace std;

void markMajorOdd(int a, int b, int mark[]) {
    for (int i = a; i <= b; i++) {
        int oddSum = 0, evenSum = 0;
        for (int j = 2; j < i; j++) {
            if (i % j == 0 && j % 2 == 0)
                evenSum += j;
            else if (i % j == 0 && j % 2 == 1)
                oddSum += j;
        }
        if (oddSum - evenSum > 0)
            mark[i - a] = 1;
    }
}

int firstMarked(int mark[], int a, int b) {
    for (int i = 0; i <= b - a; i++)
        if (mark[i] == 1)
            return a + i;
    return 0;
}

int majImp(int a, int b) {
    int mark[10005] = {0};
    markMajorOdd(a, b, mark);
    return firstMarked(mark, a, b);
}

int main() {
    int a, b;
    cin >> a >> b;
    cout << majImp(a, b);
    return 0;
}
