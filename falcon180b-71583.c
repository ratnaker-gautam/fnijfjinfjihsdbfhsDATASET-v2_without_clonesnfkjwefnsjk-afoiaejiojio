//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ROWS 30
#define COLS 30
#define NUM_THREADS 4

int board[ROWS][COLS];

void *runner(void *arg) {
    int row = *((int *) arg);
    int col = 0;
    int count = 0;

    while (col < COLS) {
        if (board[row][col] == 1) {
            count++;
        }
        col++;
    }

    if (count == 3) {
        board[row][col - 1] = 1;
    } else if (count < 2) {
        board[row][col - 1] = 0;
    } else if (count > 3) {
        board[row][col - 1] = 0;
    } else {
        board[row][col - 1] = 1;
    }

    return NULL;
}

void initBoard() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }

    board[0][0] = 1;
    board[0][1] = 1;
    board[0][2] = 1;
    board[1][1] = 1;
    board[2][0] = 1;
    board[2][1] = 1;
    board[2][2] = 1;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];

    initBoard();

    for (i = 0; i < NUM_THREADS; i++) {
        int row = i * (ROWS / NUM_THREADS);
        pthread_create(&threads[i], NULL, runner, &row);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}