#include <stdlib.h>

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** matrixReshape(int** mat, int matSize, int* matColSize, int r, int c,
                    int* returnSize, int** returnColumnSizes) {
    if (mat == NULL || matSize <= 0 || matColSize == NULL || matColSize[0] <= 0) {
        *returnSize = 0;
        *returnColumnSizes = NULL;
        return NULL;
    }

    int m = matSize;
    int n = matColSize[0];
    int total = m * n;

    if (total != r * c) {
        r = m;
        c = n;
    }

    *returnSize = r;
    *returnColumnSizes = (int*)malloc((size_t)r * sizeof(int));
    int** res = (int**)malloc((size_t)r * sizeof(int*));

    if (*returnColumnSizes == NULL || res == NULL) {
        free(*returnColumnSizes);
        free(res);
        *returnSize = 0;
        return NULL;
    }

    for (int i = 0; i < r; i++) {
        (*returnColumnSizes)[i] = c;
        res[i] = (int*)malloc((size_t)c * sizeof(int));
        if (res[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(res[j]);
            }
            free(res);
            free(*returnColumnSizes);
            *returnColumnSizes = NULL;
            *returnSize = 0;
            return NULL;
        }
    }

    for (int k = 0; k < total; k++) {
        res[k / c][k % c] = mat[k / n][k % n];
    }

    return res;
}