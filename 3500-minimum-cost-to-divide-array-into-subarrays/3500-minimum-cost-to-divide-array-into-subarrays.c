#include <limits.h>
#include <stdlib.h>

long long minimumCost(int* nums, int numsSize, int* cost, int costSize, int k) {
    int n = numsSize;
    
    // Allocate prefix sum and DP arrays
    long long* s = (long long*)calloc(n + 1, sizeof(long long));
    long long* c = (long long*)calloc(n + 1, sizeof(long long));
    long long* dp = (long long*)malloc((n + 1) * sizeof(long long));

    // Compute prefix sums and initialize DP table
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        s[i + 1] = s[i] + nums[i];
        c[i + 1] = c[i] + cost[i];
        dp[i + 1] = LLONG_MAX;
    }

    // Fill DP table
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {
            long long currentCost = dp[j] + s[i] * (c[i] - c[j]) + (long long)k * (c[n] - c[j]);
            if (currentCost < dp[i]) {
                dp[i] = currentCost;
            }
        }
    }

    long long result = dp[n];

    // Free dynamically allocated memory
    free(s);
    free(c);
    free(dp);

    return result;
}
