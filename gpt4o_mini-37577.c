//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ROWS_A 4
#define COLS_A 4
#define ROWS_B 4
#define COLS_B 4
#define THREAD_COUNT 4

int matrixA[ROWS_A][COLS_A] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12},
    {13, 14, 15, 16}
};

int matrixB[ROWS_B][COLS_B] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12},
    {13, 14, 15, 16}
};

int result[ROWS_A][COLS_B];

typedef struct {
    int row;
    int col;
} ThreadData;

void *multiply(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int sum = 0;

    for (int k = 0; k < COLS_A; k++) {
        sum += matrixA[data->row][k] * matrixB[k][data->col];
    }

    result[data->row][data->col] = sum;
    pthread_exit(0);
}

int main() {
    pthread_t threads[ROWS_A][COLS_B];
    ThreadData threadData[ROWS_A][COLS_B];

    // Initialize result matrix to zero
    for (int i = 0; i < ROWS_A; i++) {
        for (int j = 0; j < COLS_B; j++) {
            result[i][j] = 0;
        }
    }

    // Create threads for each element in the result matrix
    for (int i = 0; i < ROWS_A; i++) {
        for (int j = 0; j < COLS_B; j++) {
            threadData[i][j].row = i;
            threadData[i][j].col = j;
            pthread_create(&threads[i][j], NULL, multiply, (void *)&threadData[i][j]);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < ROWS_A; i++) {
        for (int j = 0; j < COLS_B; j++) {
            pthread_join(threads[i][j], NULL);
        }
    }

    // Print the result matrix
    printf("Resultant Matrix:\n");
    for (int i = 0; i < ROWS_A; i++) {
        for (int j = 0; j < COLS_B; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    return 0;
}