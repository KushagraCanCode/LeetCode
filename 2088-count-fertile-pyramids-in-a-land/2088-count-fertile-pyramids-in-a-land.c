#include <stdlib.h>

static inline int min3(int a, int b, int c) {
    int m = a < b ? a : b;
    return m < c ? m : c;
}

int countPyramids(int** grid, int gridSize, int* gridColSize) {
    int m = gridSize;
    int n = gridColSize[0];
    int total = 0;

    // Allocate a 1D flat array to act as our m x n DP table
    int* dp = (int*)malloc(m * n * sizeof(int));

    // Pass 1: Upright pyramids (bottom-to-top)
    // dp[i * n + j] = max height of pyramid with apex at (i, j)
    for (int i = m - 1; i >= 0; --i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] == 0) {
                dp[i * n + j] = 0;
            } else if (i == m - 1 || j == 0 || j == n - 1) {
                dp[i * n + j] = 1;
            } else {
                int belowLeft  = dp[(i + 1) * n + (j - 1)];
                int belowMid   = dp[(i + 1) * n + j];
                int belowRight = dp[(i + 1) * n + (j + 1)];
                
                dp[i * n + j] = 1 + min3(belowLeft, belowMid, belowRight);
                total += dp[i * n + j] - 1; // A pyramid of height h gives (h - 1) valid plots
            }
        }
    }

    // Pass 2: Inverse pyramids (top-to-bottom)
    // Reuse the dp array to store max height of inverse pyramid with apex at (i, j)
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] == 0) {
                dp[i * n + j] = 0;
            } else if (i == 0 || j == 0 || j == n - 1) {
                dp[i * n + j] = 1;
            } else {
                int aboveLeft  = dp[(i - 1) * n + (j - 1)];
                int aboveMid   = dp[(i - 1) * n + j];
                int aboveRight = dp[(i - 1) * n + (j + 1)];
                
                dp[i * n + j] = 1 + min3(aboveLeft, aboveMid, aboveRight);
                total += dp[i * n + j] - 1;
            }
        }
    }

    free(dp);
    return total;
}
