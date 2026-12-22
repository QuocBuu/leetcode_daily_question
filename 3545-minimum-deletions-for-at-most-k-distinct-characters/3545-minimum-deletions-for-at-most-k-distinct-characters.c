int cmp(const void* a, const void* b) {
    return (*(int*)a) - (*(int*)b);
}
int minDeletion(char* s, int k) {
    int arr[26] = {0};
    for (int i = 0; s[i] != '\0'; i++) {
        arr[s[i] - 'a']++;
    }

    qsort(arr, 26, sizeof(int), cmp);
    int ret = 0;
    for (int i = 0; i < 26 - k; i++) {
        ret += arr[i];
    }
    return ret;
}