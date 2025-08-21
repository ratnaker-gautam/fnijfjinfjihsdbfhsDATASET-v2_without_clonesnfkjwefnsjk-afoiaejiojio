//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_ROWS 20
#define MAX_COLS 20
#define ALIVE 1
#define DEAD 0

int board[MAX_ROWS][MAX_COLS];
int num_threads;

void *run(void *arg) {
    int row = *(int *) arg;
    int col;
    int sum = 0;

    for (col = 0; col < MAX_COLS; col++) {
        sum += board[(row + 1) % MAX_ROWS][col];
        sum += board[(row - 1) % MAX_ROWS][col];
        sum += board[row][(col + 1) % MAX_COLS];
        sum += board[row][(col - 1) % MAX_COLS];
    }

    if (board[row][col] == ALIVE && (sum < 2 || sum > 3)) {
        board[row][col] = DEAD;
    } else if (board[row][col] == DEAD && sum == 3) {
        board[row][col] = ALIVE;
    }
}

int main() {
    int i, j;
    pthread_t threads[MAX_ROWS * MAX_COLS];
    srand(time(NULL));

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }

    num_threads = MAX_ROWS * MAX_COLS;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            pthread_create(&threads[i * MAX_COLS + j], NULL, run, &i);
        }
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}