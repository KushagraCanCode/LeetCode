#include <stdio.h>

static inline int max(int a, int b) {
    return a > b ? a : b;
}

static inline int min(int a, int b) {
    return a < b ? a : b;
}

int longestSubarray(int* nums, int numsSize) {
    int ans = 1;
    int prevLen = 0;
    int l = 0;

    while (l < numsSize) {
        int r = l;
        // Find the end of the current maximal non-decreasing segment
        while (r + 1 < numsSize && nums[r] <= nums[r + 1]) {
            r++;
        }
        
        int currLen = r - l + 1;
        
        // Option 1: Extend the current segment by 1 using an adjacent element (if available)
        ans = max(ans, min(numsSize, currLen + 1));
        
        // Option 2: Merge the previous segment and current segment by replacing a boundary element
        if (l > 0) {
            // Check if replacing nums[l - 1] bridges the gap (nums[l - 2] <= nums[l]),
            // or if replacing nums[l] bridges the gap (nums[l - 1] <= nums[l + 1])
            if (prevLen == 1 || currLen == 1 || nums[l - 2] <= nums[l] || nums[l - 1] <= nums[l + 1]) {
                ans = max(ans, prevLen + currLen);
            }
        }
        
        prevLen = currLen;
        l = r + 1;
    }

    return ans;
}
