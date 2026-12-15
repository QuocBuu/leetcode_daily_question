/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
void farmer(int i, int j, int* arr, int** land, int row, int col) {
    if (i < 0 || j < 0 || i >= row || j >= col || land[i][j] != 1) {
        return;
    }

    land[i][j] = 0;
    if (i < arr[0]) {
        arr[0] = i;
    }
    if (j < arr[1]) {
        arr[1] = j;
    }
    if (i > arr[2]) {
        arr[2] = i;
    }
    if (j > arr[3]) {
        arr[3] = j;
    }

    farmer(i + 1, j, arr, land, row, col);
    farmer(i - 1, j, arr, land, row, col);
    farmer(i, j + 1, arr, land, row, col);
    farmer(i, j - 1, arr, land, row, col);
}

int** findFarmland(int** land, int landSize, int* landColSize, int* returnSize, int** returnColumnSizes) {
    int landCol = landColSize[0];
    int capacity = (landSize * landCol + 1) / 2;

    int** output = malloc(sizeof(int*) * capacity);
    *returnColumnSizes = malloc(sizeof(int) * capacity);
    *returnSize = 0;

    for (int i = 0; i < landSize; i++) {
        for (int j = 0; j < landCol; j++) {
            if (land[i][j] == 1) {
                int* arr = malloc(4 * sizeof(int));
                arr[0] = i;
                arr[1] = j;
                arr[2] = i;
                arr[3] = j;                
                farmer(i, j, arr, land, landSize, landCol);
                output[(*returnSize)] = arr;
                (*returnColumnSizes)[(*returnSize)++] = 4;
            }
        }
    }

    return output;
}