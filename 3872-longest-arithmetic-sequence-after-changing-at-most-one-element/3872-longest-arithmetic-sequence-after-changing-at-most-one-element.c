int longestArithmetic(int* nums, int numsSize) {
    int n = numsSize;

    // pre[i][0]: length, pre[i][1]: common difference
    int (*pre)[2] = malloc(sizeof(int[2]) * n);

    pre[0][0] = 1;
    pre[0][1] = 0;
    int ans = 1;

    for (int i = 1; i < n; i++) {
        int d = nums[i] - nums[i - 1];

        if (i > 1 && pre[i - 1][1] == d) {
            pre[i][0] = pre[i - 1][0] + 1;
            pre[i][1] = d;
        } else {
            pre[i][0] = 2;
            pre[i][1] = d;
        }

        if (pre[i][0] > ans) ans = pre[i][0];
    }

    if (ans == n) {
        free(pre);
        return n;
    }

    ans++;

    int (*suf)[2] = malloc(sizeof(int[2]) * n);

    suf[n - 1][0] = 1;
    suf[n - 1][1] = 0;

    for (int i = n - 2; i >= 0; i--) {
        int d = nums[i + 1] - nums[i];

        if (i < n - 2 && suf[i + 1][1] == d) {
            suf[i][0] = suf[i + 1][0] + 1;
            suf[i][1] = d;
        } else {
            suf[i][0] = 2;
            suf[i][1] = d;
        }
    }

    for (int i = 1; i < n - 1; i++) {
        int d = nums[i + 1] - nums[i - 1];

        if (d % 2 != 0) {
            continue;
        }
        int diff = d / 2;

        if (pre[i - 1][1] == diff) {
            if (pre[i - 1][0] + 2 > ans) ans = pre[i - 1][0] + 2;
        }

        if (suf[i + 1][1] == diff) {
            if (suf[i + 1][0] + 2 > ans) ans = suf[i + 1][0] + 2;
        }

        if (pre[i - 1][1] == diff && suf[i + 1][1] == diff) {
            if (pre[i - 1][0] + suf[i + 1][0] + 1 > ans)
                ans = pre[i - 1][0] + suf[i + 1][0] + 1;
        }
    }

    free(pre);
    free(suf);
    return ans;
}