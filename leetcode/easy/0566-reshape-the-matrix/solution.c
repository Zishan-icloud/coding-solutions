/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
#include <stdlib.h>

int** matrixReshape(int** mat, int matSize, int* matColSize,
                    int r, int c, int* returnSize,
                    int** returnColumnSizes) {

    if (matSize * matColSize[0] != r * c) {
        *returnSize = matSize;
        *returnColumnSizes = malloc(matSize * sizeof(int));
        for (int i = 0; i < matSize; i++)
            (*returnColumnSizes)[i] = matColSize[i];
        return mat;
    }

    *returnSize = r;
    *returnColumnSizes = malloc(r * sizeof(int));
    int** result = malloc(r * sizeof(int*));

    for (int i = 0; i < r; i++) {
        result[i] = malloc(c * sizeof(int));
        (*returnColumnSizes)[i] = c;
        for (int j = 0; j < c; j++) {
            int index = i * c + j;
            result[i][j] = mat[index / matColSize[0]]
                                 [index % matColSize[0]];
        }
    }

    return result;
}