int minimumAverageDifference(int* nums, int numsSize) {
    if (numsSize == 1) {
        return 0;
    }

    long long rightSum = 0;
    for (int i = 0; i < numsSize; i++) {
        rightSum += nums[i];
    }

    long long ret = LLONG_MAX;
    int k = 0;
    long long leftSum = 0;
    for (int i = 0; i < numsSize; i++) {
        leftSum += nums[i];
        rightSum -= nums[i];
        long long val = 0;
        if (i < numsSize - 1) {
            val = (leftSum / (i + 1)) - (rightSum / (numsSize - i - 1));
        }
        else {
            val = (leftSum / (i + 1));
        }

        // printf("left: %d/%d; right %d/%d\n", leftSum, i+1, rightSum, numsSize - i - 1);

        if (val < 0) {
            val = -val;
        }
        if (ret > val) {
            ret = val;
            k = i;
        }
    }

    return k;
}