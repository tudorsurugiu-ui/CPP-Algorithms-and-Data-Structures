/*
 * Problem: Beach sand filling (Bac Vara 2022, S3.2)
 * Source:  https://zecelainfo.ro/problems/bac-vara-2022-3-2
 *
 * Summary: A beach is an m x n grid of plots with heights from 1 to 10.
 *          A plot gets sand only if it is strictly lower than its lowest
 *          neighbor (up, down, left, right), and it is raised to that
 *          neighbor's height. Print the total amount of sand added.
 *
 * Idea:    Border the grid with the value 11, which is higher than any
 *          real plot, so it can never be the lowest neighbor. Then every
 *          plot has exactly 4 neighbors and no edge cases are needed.
 *          For each plot, find the lowest of its 4 neighbors and add
 *          the difference if the plot is lower.
 *
 * Time:    O(m * n)  - each plot looks at 4 neighbors
 * Space:   O(m * n)  - the bordered grid
 */

#include <iostream>
using namespace std;

int main() {
    int m, n, height[105][105];
    cin >> m >> n;
    for (int i = 0; i <= m + 1; i++) {
        for (int j = 0; j <= n + 1; j++) {
            if (i == 0 || j == 0 || i == m + 1 || j == n + 1) {
                height[i][j] = 11;     // border: higher than any real plot
            } else {
                cin >> height[i][j];
            }
        }
    }
    int total = 0;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            int lowest = height[i - 1][j];
            if (lowest > height[i][j + 1])
                lowest = height[i][j + 1];
            if (lowest > height[i + 1][j])
                lowest = height[i + 1][j];
            if (lowest > height[i][j - 1])
                lowest = height[i][j - 1];
            if (lowest > height[i][j]) {
                total = lowest - height[i][j] + total;
            }
        }
    }
    cout << total;
    return 0;
}
