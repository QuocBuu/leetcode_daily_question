int minLights(int* lights, int lightsSize) {
    int* arr = calloc((size_t)lightsSize + 1, sizeof(*arr));

    for (int i = 0; i < lightsSize; i++) {
        int val = lights[i];
        if (val > 0) {
            int l = i - val > 0 ? i - val : 0;
            int r = i + val + 1 < lightsSize ? i + val + 1 : lightsSize;
            arr[l] += 1;
            arr[r] -= 1;
        }
    }
    arr[lightsSize] += 1;

    int isLit = 0, len = 0;
    int ret = 0;
    for (int i = 0; i <= lightsSize; i++) {
        isLit += arr[i];

        if (isLit > 0) {
            ret += (len + 2) / 3;
            len = 0;
        } else {
            len++;
        }
    }

    free(arr);
    return ret;
}