//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define M 1000000
#define N 100

int main() {
    int arr[M][N];
    int i, j, k, l;
    int n, m;
    int max_val = 0;

    // Initialize the arrays
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            arr[i][j] = i * j;
        }
    }

    // Find the maximum value in each row
    for (i = 0; i < M; i++) {
        max_val = arr[i][0];
        for (j = 1; j < N; j++) {
            if (arr[i][j] > max_val) {
                max_val = arr[i][j];
            }
        }
    }

    // Find the maximum value in each column
    for (j = 0; j < N; j++) {
        max_val = arr[0][j];
        for (i = 1; i < M; i++) {
            if (arr[i][j] > max_val) {
                max_val = arr[i][j];
            }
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

    // Print the maximum value
    printf("The maximum value in the matrix is %d\n", max_val);

    return 0;
}