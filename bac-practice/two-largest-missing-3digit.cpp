/*
 * Problem: Two largest missing 3-digit numbers (Bac, efficient algorithm)
 * Source:  https://zecelainfo.ro/problems/bac-frecventa-nrlipsa
 *
 * Summary: The file bac.txt contains up to 100,000 natural numbers.
 *          Print the two largest 3-digit numbers that do NOT appear in it,
 *          largest first, or NU if fewer than two are missing.
 *
 * Idea:    Frequency array. While reading, mark every 3-digit value that
 *          appears (seen[x] = 1). Then scan from 999 down to 100 and stop
 *          as soon as two unmarked values are found. The sequence itself
 *          is never stored.
 *
 * Time:    O(n + 900)  - one pass through the file, one pass over 100..999
 * Space:   O(1)        - a fixed array of 1000 flags, independent of n
 */

#include <iostream>
#include <fstream>
using namespace std;

ifstream fin("bac.txt");

int main() {
    int x, seen[1000] = {0};
    while (fin >> x) {
        if (x >= 100 && x <= 999)
            seen[x] = 1;
    }

    int found = 0;
    int missing[2];
    for (int i = 999; i >= 100 && found < 2; i--) {
        if (seen[i] == 0)
            missing[found++] = i;
    }

    if (found == 2)
        cout << missing[0] << " " << missing[1];
    else
        cout << "NU";
    return 0;
}
