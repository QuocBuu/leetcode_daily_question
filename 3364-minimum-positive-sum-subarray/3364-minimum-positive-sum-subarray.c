int minimumSumSubarray(int* nums, int numsSize, int l, int r) {
    int min = INT_MAX;
    for (int len = l; len <= r && len <= numsSize; len++) {
        int sum = 0;

        for (int i = 0; i < len; i++) {
            sum += nums[i];
        }

        if (sum > 0 && sum < min) {
            min = sum;
        }

        for (int i = len; i < numsSize; i++) {
            sum += nums[i] - nums[i - len];
            if (sum > 0 && sum < min) {
                min = sum;
            } 
        }
    }

    return min == INT_MAX ? -1 : min;
}