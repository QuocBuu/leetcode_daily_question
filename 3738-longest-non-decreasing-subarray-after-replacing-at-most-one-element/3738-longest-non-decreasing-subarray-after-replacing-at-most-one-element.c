int longestSubarray(int* nums, int numsSize) {
    int left = 0;
    int pre = 0;
    int ret = 1;
    while (left < numsSize) {
        int right = left;
        while (right+1 < numsSize && nums[right] <= nums[right + 1]) {
            right++;
            printf("%d\n", right);
        }

        int len = right - left + 1;
        ret = fmax(ret, fmin(numsSize, len + 1));
        printf("len = %d\n", len);
        if (left > 0 && (pre == 1 || len == 1 || nums[left - 2] <= nums[left] || nums[left-1] <= nums[left + 1])) {
            ret = fmax(ret, pre + len);
        }
        pre = len;
        left = right + 1;
    }

    return ret;
}