int firstMatchingIndex(char* s) {
    int n = strlen(s);
    if (n == 1) {
        return 0;
    }
    
    for (int i = 0; i <= (n >> 1); i++) {
        // printf("%d\n", i);
        if (s[i] == s[n - i - 1]) {
            return i;
        }
    }

    return -1;
}