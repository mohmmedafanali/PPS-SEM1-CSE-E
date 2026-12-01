# Reshape the Matrix

![Difficulty](https://img.shields.io/badge/Difficulty-Easy-green)

## Problem

In MATLAB, there is a handy function called `reshape` which can reshape an `m x n` matrix into a new one with a different size `r x c` keeping its original data.

You are given an `m x n` matrix `mat` and two integers `r` and `c` representing the number of rows and the number of columns of the wanted reshaped matrix.

The reshaped matrix should be filled with all the elements of the original matrix in the same row-traversing order as they were.

If the `reshape` operation with given parameters is possible and legal, output the new reshaped matrix; Otherwise, output the original matrix.

 

Original
C
 **Example 1:** 

```
Input: mat = [[1,2],[3,4]], r = 1, c = 4
Output: [[1,2,3,4]]

```

 **Example 2:** 

```
Input: mat = [[1,2],[3,4]], r = 2, c = 4
Output: [[1,2],[3,4]]

```

 

 **Constraints:** 

- m == mat.length
- n == mat[i].length
- 1 <= m, n <= 100
- -1000 <= mat[i][j] <= 1000
- 1 <= r, c <= 300

## Solution

**Language:** C  
**Runtime:** 0 ms (beats 100.00%)  
**Memory:** 16 MB (beats 11.25%)  
**Submitted:** 2026-12-01T09:36:15.271Z  

```c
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
```

---

[View on LeetCode](https://leetcode.com/problems/reshape-the-matrix/)