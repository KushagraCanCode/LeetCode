#include <stdlib.h>

int cmp(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int minDeletion(char* s, int k) {
    int freq[26] = {0};
    
    // Count frequency of each lowercase character
    for (int i = 0; s[i] != '\0'; i++) {
        freq[s[i] - 'a']++;
    }
    
    // Sort frequencies in ascending order
    qsort(freq, 26, sizeof(int), cmp);
    
    // Sum the smallest (26 - k) frequencies to delete the rarest characters
    int deletions = 0;
    for (int i = 0; i < 26 - k; i++) {
        deletions += freq[i];
    }
    
    return deletions;
}
