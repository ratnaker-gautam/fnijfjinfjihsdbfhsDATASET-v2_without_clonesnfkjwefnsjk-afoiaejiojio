//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define M 1000
#define N 100

int main() {
    int arr[M][N];
    int i, j, k, l, m, n;
    int max_row = 0, max_col = 0, max_val = 0;

    // Generate a random matrix
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            arr[i][j] = (int)rand() % 100;
            if (arr[i][j] > max_val) {
                max_val = arr[i][j];
                max_row = i;
                max_col = j;
            }
        }
    }

    // Find the maximum value in each row and column
    for (i = 0; i < M; i++) {
        int max_row_val = arr[i][0];
        for (j = 1; j < N; j++) {
            if (arr[i][j] > max_row_val) {
                max_row_val = arr[i][j];
            }
        }
        if (max_row_val > max_val) {
            max_val = max_row_val;
            max_row = i;
        }
    }

    // Find the maximum value in the matrix
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            if (arr[i][j] > max_val) {
                max_val = arr[i][j];
            }
        }
    }

    // Print the results
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
    printf("Maximum row: %d, Maximum column: %d, Maximum value: %d\n", max_row, max_col, max_val);

    return 0;
}