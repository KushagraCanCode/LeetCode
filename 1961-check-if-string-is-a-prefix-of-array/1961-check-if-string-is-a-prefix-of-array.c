#include <stdbool.h>
#include <string.h>

bool isPrefixString(char* s, char** words, int wordsSize) {
    int sIdx = 0;
    int sLen = strlen(s);

    for (int i = 0; i < wordsSize; i++) {
        for (int j = 0; words[i][j] != '\0'; j++) {
            // Return false if s ends mid-word or characters don't match
            if (sIdx >= sLen || s[sIdx] != words[i][j]) {
                return false;
            }
            sIdx++;
        }
        // Return true only when s matches completely at a word boundary
        if (sIdx == sLen) {
            return true;
        }
    }

    return false;
}
