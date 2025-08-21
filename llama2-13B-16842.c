//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define M 1000
#define N 100

int main() {
    int arr[M][N];
    int i, j, k, l, m, n;
    int max_val = 0;
    int min_val = 1000;

    // Generate a random matrix
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            arr[i][j] = (int) (rand() % 100) + 1;
            if (arr[i][j] > max_val) {
                max_val = arr[i][j];
            }
            if (arr[i][j] < min_val) {
                min_val = arr[i][j];
            }
        }
    }

    // Find the maximum and minimum values in each row
    for (i = 0; i < M; i++) {
        max_val = arr[i][0];
        min_val = arr[i][N - 1];
        for (j = 1; j < N - 1; j++) {
            if (arr[i][j] > max_val) {
                max_val = arr[i][j];
            }
            if (arr[i][j] < min_val) {
                min_val = arr[i][j];
            }
        }
    }

    // Find the maximum and minimum values in each column
    for (j = 0; j < N; j++) {
        max_val = arr[0][j];
        min_val = arr[M - 1][j];
        for (i = 1; i < M; i++) {
            if (arr[i][j] > max_val) {
                max_val = arr[i][j];
            }
            if (arr[i][j] < min_val) {
                min_val = arr[i][j];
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
    printf("\n");
    printf("Maximum value: %d\n", max_val);
    printf("Minimum value: %d\n", min_val);

    return 0;
}