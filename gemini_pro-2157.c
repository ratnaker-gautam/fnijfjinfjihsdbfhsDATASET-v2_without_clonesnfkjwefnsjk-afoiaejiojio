//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define DIM 20
#define GEN 100

// game of life board
int board[DIM][DIM];

// thread data
typedef struct {
    int start_row;
    int end_row;
} thread_data_t;

// thread function
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    // get thread data
    int start_row = data->start_row;
    int end_row = data->end_row;

    // update board
    for (int row = start_row; row < end_row; row++) {
        for (int col = 0; col < DIM; col++) {
            int count = 0;

            // count neighbors
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0) {
                        continue;
                    }

                    int neighbor_row = row + i;
                    int neighbor_col = col + j;

                    if (neighbor_row < 0 || neighbor_row >= DIM || neighbor_col < 0 || neighbor_col >= DIM) {
                        continue;
                    }

                    if (board[neighbor_row][neighbor_col] == 1) {
                        count++;
                    }
                }
            }

            // update cell
            if (board[row][col] == 1) {
                if (count == 2 || count == 3) {
                    board[row][col] = 1;
                } else {
                    board[row][col] = 0;
                }
            } else {
                if (count == 3) {
                    board[row][col] = 1;
                }
            }
        }
    }

    return NULL;
}

int main() {
    // initialize random number generator
    srand(time(NULL));

    // initialize board
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // create thread pool
    pthread_t threads[DIM];

    // create thread data
    thread_data_t data[DIM];

    // create threads
    for (int i = 0; i < DIM; i++) {
        data[i].start_row = i;
        data[i].end_row = i + 1;

        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // join threads
    for (int i = 0; i < DIM; i++) {
        pthread_join(threads[i], NULL);
    }

    // print board
    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            printf("%d ", board[i][j]);
        }

        printf("\n");
    }

    return 0;
}