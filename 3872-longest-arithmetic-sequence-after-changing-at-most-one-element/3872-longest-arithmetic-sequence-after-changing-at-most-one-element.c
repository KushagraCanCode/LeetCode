#include <stdlib.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

int longestArithmetic(int* nums, int numsSize) {
    if (numsSize <= 2) {
        return numsSize;
    }

    int* left = (int*)malloc(numsSize * sizeof(int));
    int* right = (int*)malloc(numsSize * sizeof(int));

    // Any two consecutive elements form an arithmetic subarray of length at least 2
    for (int i = 0; i < numsSize; i++) {
        left[i] = 2;
        right[i] = 2;
    }
    left[0] = 1;
    right[numsSize - 1] = 1;

    // 1. Longest arithmetic subarray ending at index i
    for (int i = 2; i < numsSize; i++) {
        if ((long long)nums[i] - nums[i - 1] == (long long)nums[i - 1] - nums[i - 2]) {
            left[i] = left[i - 1] + 1;
        }
    }

    // 2. Longest arithmetic subarray starting at index i
    for (int i = numsSize - 3; i >= 0; i--) {
        if ((long long)nums[i + 1] - nums[i] == (long long)nums[i + 2] - nums[i + 1]) {
            right[i] = right[i + 1] + 1;
        }
    }

    // Base answer: changing the first or last element extends the adjacent run by 1
    int ans = MAX(right[1] + 1, left[numsSize - 2] + 1);

    // 3. Try changing each middle element nums[i]
    for (int i = 1; i < numsSize - 1; i++) {
        int l = i - 1;
        int r = i + 1;

        // Extend only the left run or only the right run
        ans = MAX(ans, left[l] + 1);
        ans = MAX(ans, right[r] + 1);

        // Bridge both runs if the gap between nums[l] and nums[r] is even
        long long totalDiff = (long long)nums[r] - nums[l];
        if (totalDiff % 2 == 0) {
            long long step = totalDiff / 2;
            int mergedLen = 3; // nums[l], modified nums[i], nums[r]

            if (l > 0 && ((long long)nums[l] - nums[l - 1] == step)) {
                mergedLen += left[l] - 1;
            }
            if (r < numsSize - 1 && ((long long)nums[r + 1] - nums[r] == step)) {
                mergedLen += right[r] - 1;
            }

            ans = MAX(ans, mergedLen);
        }
    }

    free(left);
    free(right);

    return ans;
}
