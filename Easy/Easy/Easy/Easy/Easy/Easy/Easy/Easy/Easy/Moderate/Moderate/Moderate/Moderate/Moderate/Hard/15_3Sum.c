/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
#include <stdlib.h>

static int compareInts(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int** threeSum(int* nums, int numsSize, int* returnSize,
               int** returnColumnSizes) {
    int **result = NULL;
    int *columnSizes = NULL;
    int size = 0;
    int capacity = 0;

    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (numsSize < 3) {
        return NULL;
    }

    qsort(nums, numsSize, sizeof(int), compareInts);

    for (int i = 0; i < numsSize - 2; i++) {
        if (nums[i] > 0) {
            break;
        }
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long long sum = (long long)nums[i] + nums[left] + nums[right];

            if (sum < 0) {
                left++;
            } else if (sum > 0) {
                right--;
            } else {
                if (size == capacity) {
                    capacity = capacity == 0 ? 8 : capacity * 2;
                    result = realloc(result, capacity * sizeof(*result));
                    columnSizes = realloc(columnSizes,
                                          capacity * sizeof(*columnSizes));
                }

                result[size] = malloc(3 * sizeof(**result));
                result[size][0] = nums[i];
                result[size][1] = nums[left];
                result[size][2] = nums[right];
                columnSizes[size] = 3;
                size++;

                left++;
                right--;

                while (left < right && nums[left] == nums[left - 1]) {
                    left++;
                }
                while (left < right && nums[right] == nums[right + 1]) {
                    right--;
                }
            }
        }
    }

    *returnSize = size;
    *returnColumnSizes = columnSizes;
    return result;
}
