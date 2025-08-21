//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 5
#define ROWS 10
#define COLS 10

int board[ROWS][COLS];
int thread_id[NUM_THREADS];

void *runner(void *param) {
    int i, j, k;
    int id = *(int *) param;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                for (k = 0; k < NUM_THREADS; k++) {
                    if (thread_id[k]!= id) {
                        board[i][j] = thread_id[k];
                        break;
                    }
                }
            }
        }
    }

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        thread_id[i] = i + 1;
        pthread_create(&threads[i], NULL, runner, &thread_id[i]);
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                board[i][j] = -1;
            }
        }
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