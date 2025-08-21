//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 100
#define COLS 100

int main() {
    srand(time(NULL));

    int matrix[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 2; // 0 = empty, 1 = occupied
        }
    }

    // print the initial state of the matrix
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    int percolates = 0;
    int i, j, k;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (matrix[i][j] == 0) {
                matrix[i][j] = 1;
                k = i;
                while (k > 0 && matrix[k-1][j] == 0) {
                    matrix[k-1][j] = 1;
                    k--;
                }
                while (k < ROWS-1 && matrix[k+1][j] == 0) {
                    matrix[k+1][j] = 1;
                    k++;
                }
                while (j > 0 && matrix[i][j-1] == 0) {
                    matrix[i][j-1] = 1;
                    j--;
                }
                while (j < COLS-1 && matrix[i][j+1] == 0) {
                    matrix[i][j+1] = 1;
                    j++;
                }
                if (matrix[k-1][j] == 1 && matrix[k+1][j] == 1 && matrix[i][j-1] == 1 && matrix[i][j+1] == 1) {
                    percolates++;
                }
            }
        }
    }

    printf("Percolation percentage: %f\n", (double)percolates / (double)(ROWS * COLS) * 100);

    return 0;
}