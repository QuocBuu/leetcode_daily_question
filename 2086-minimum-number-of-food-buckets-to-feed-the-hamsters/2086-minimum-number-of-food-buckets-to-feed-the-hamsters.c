int minimumBuckets(char* hamsters) {
    int n = strlen(hamsters);
    int ret = 0;
    for (int i = 0; i < n; i++) {
        if (hamsters[i] == 'H') {
            if (i + 1 < n && hamsters[i+1] == '.') {
                ret++;
                i += 2;
            }
            else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                ret++;
            }
            else {
                return -1;
            }
        }
    }

    return ret;
}