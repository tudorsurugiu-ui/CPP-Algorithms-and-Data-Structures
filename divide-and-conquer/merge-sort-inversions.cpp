/*
 * Problem: Merge Sort - counting inversions
 * Source:  https://zecelainfo.ro/problems/dei-sort-mergesort-numar-inversiuni
 *
 * Summary: Given an array of n integers, count the pairs (i, j) with
 *          i < j and a[i] > a[j] (inversions).
 *
 * Idea:    Divide and conquer. Merge Sort splits the array in half,
 *          sorts each half recursively, then merges them. During the merge,
 *          whenever we take an element from the right half, every element
 *          still left in the left half is bigger than it, so we add
 *          (mij - first_half + 1) inversions at once.
 *
 * Time:    O(n log n)  - log n levels, O(n) work per level
 * Space:   O(n)        - the temporary array tmp
 */

#include <iostream>
using namespace std;

int a[100005], tmp[100005];
long long number_of_inversions = 0;

void Merge(int st, int dr, int mij) {
    int k = 0;
    int first_half = st;
    int second_half = mij + 1;
    while (first_half <= mij && second_half <= dr) {
        if (a[first_half] <= a[second_half]) {
            tmp[++k] = a[first_half++];
        } else {
            tmp[++k] = a[second_half++];
            number_of_inversions += mij - first_half + 1;
        }
    }
    while (first_half <= mij)
        tmp[++k] = a[first_half++];
    while (second_half <= dr)
        tmp[++k] = a[second_half++];

    for (int i = 1; i <= k; i++)
        a[st + i - 1] = tmp[i];
}

void MergeSort(int st, int dr) {
    if (st >= dr) return;
    int mij = (st + dr) / 2;
    MergeSort(st, mij);
    MergeSort(mij + 1, dr);
    Merge(st, dr, mij);
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    MergeSort(1, n);
    cout << number_of_inversions;
    return 0;
}