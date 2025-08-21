//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ROWS 5
#define COLS 5

int A[ROWS][COLS] = {{1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}, {11, 12, 13, 14, 15}, {16, 17, 18, 19, 20}, {21, 22, 23, 24, 25}};
int B[ROWS][COLS] = {{2, 3, 4, 5, 6}, {7, 8, 9, 10, 11}, {12, 13, 14, 15, 16}, {17, 18, 19, 20, 21}, {22, 23, 24, 25, 26}};
int C[ROWS][COLS];

void *matrix_multiply(void *arg) {
    int i, j, k;
    int start_row, end_row;

    start_row = *(int *) arg;
    end_row = start_row + ROWS / 2;

    for (i = start_row; i < end_row; i++) {
        for (j = 0; j < COLS; j++) {
            for (k = 0; k < COLS; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return NULL;
}

int main() {
    int i, j, num_threads = 2;
    pthread_t threads[num_threads];

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            C[i][j] = 0;
        }
    }

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, matrix_multiply, (void *) &i);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Result:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    return 0;
}