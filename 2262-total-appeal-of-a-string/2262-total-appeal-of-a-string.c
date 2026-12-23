#include <string.h>

long long appealSum(char* s) {
    int last[26];
    for (int i = 0; i < 26; i++) {
        last[i] = -1;
    }

    long long ans = 0;
    long long n = strlen(s);

    for (long long i = 0; i < n; i++) {
        int c = s[i] - 'a';
        ans += (i - last[c]) * (n - i);
        last[c] = i;
    }

    return ans;
}
