// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

int firstBadVersion(int n) {
    int left = 1;
    int right = n;
    
    while (left < right) {
        // Prevent integer overflow when left + right exceeds INT_MAX
        int mid = left + (right - left) / 2;
        
        if (isBadVersion(mid)) {
            // mid could be the first bad version, so keep it in the search space
            right = mid;
        } else {
            // mid is good, so the first bad version must be after mid
            left = mid + 1;
        }
    }
    
    return left;
}
