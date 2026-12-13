char* replaceDigits(char* s) {
    for (int i = 1; s[i] != '\0'; i += 2) {
        s[i] = s[i - 1] + (s[i] - '0');
        if (s[i + 1] == '\0') {
            break;
        }
    }
    return s;
}
