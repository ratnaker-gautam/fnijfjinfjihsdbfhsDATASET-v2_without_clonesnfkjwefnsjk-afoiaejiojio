//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ROWS 4
#define NUM_COLS 4

int board[NUM_ROWS][NUM_COLS];
int row, col;

void initBoard() {
    for (row = 0; row < NUM_ROWS; row++) {
        for (col = 0; col < NUM_COLS; col++) {
            board[row][col] = -1;
        }
    }
}

void printBoard() {
    for (row = 0; row < NUM_ROWS; row++) {
        for (col = 0; col < NUM_COLS; col++) {
            printf("%d ", board[row][col]);
        }
        printf("\n");
    }
}

void *threadFunc(void *arg) {
    int threadID = (int) arg;
    int row = threadID / NUM_COLS;
    int col = threadID % NUM_COLS;

    int i, j, k;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if (board[i][j] == -1) {
                board[i][j] = threadID;
                break;
            }
        }
    }

    printf("Thread %d: (%d, %d)\n", threadID, row, col);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];

    initBoard();

    for (int i = 0; i < NUM_THREADS; i++) {
        int rc = pthread_create(&threads[i], NULL, threadFunc, (void *) i);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printBoard();

    return 0;
}