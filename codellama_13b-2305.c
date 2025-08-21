//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 4

void percolation_simulator(int n) {
    int i, j, count;
    int matrix[N][N];

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            matrix[i][j] = rand() % 2;
        }
    }

    for (i = 0; i < n; i++) {
        count = 0;
        for (j = 0; j < N; j++) {
            if (matrix[0][j] == 1) {
                count++;
            }
        }
        if (count == N) {
            printf("Romeo has won the game.\n");
            return;
        }
        count = 0;
        for (j = 0; j < N; j++) {
            if (matrix[N - 1][j] == 1) {
                count++;
            }
        }
        if (count == N) {
            printf("Juliet has won the game.\n");
            return;
        }
        for (j = 0; j < N; j++) {
            matrix[0][j] = rand() % 2;
        }
        for (j = 0; j < N; j++) {
            matrix[N - 1][j] = rand() % 2;
        }
    }
    printf("The game has ended in a draw.\n");
}

int main() {
    percolation_simulator(10);
    return 0;
}