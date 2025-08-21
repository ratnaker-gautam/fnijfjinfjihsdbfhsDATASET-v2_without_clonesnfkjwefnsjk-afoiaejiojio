//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 10

int main() {
    int i, j, k;
    char matrix[N][N];
    char invaded[N][N];

    // Initialize the matrix
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            matrix[i][j] = 'A' + (i + j) % 26;
        }
    }

    // Invade the matrix with a swarm of nanites
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (matrix[i][j] == 'A' + (i + j) % 26) {
                // Infect the adjacent cells
                if (i > 0 && matrix[i - 1][j] == 'A' + (i - 1 + j) % 26) {
                    matrix[i - 1][j] = 'B';
                }
                if (i < N - 1 && matrix[i + 1][j] == 'A' + (i + 1 + j) % 26) {
                    matrix[i + 1][j] = 'B';
                }
                if (j > 0 && matrix[i][j - 1] == 'A' + (i + j - 1) % 26) {
                    matrix[i][j - 1] = 'B';
                }
                if (j < N - 1 && matrix[i][j + 1] == 'A' + (i + j + 1) % 26) {
                    matrix[i][j + 1] = 'B';
                }
            }
        }
    }

    // Print the invaded matrix
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%c", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}