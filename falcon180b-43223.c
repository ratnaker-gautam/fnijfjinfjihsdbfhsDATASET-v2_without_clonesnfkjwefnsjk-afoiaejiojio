//Falcon-180B DATASET v1.0 Category: Data mining ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ROWS 1000
#define NUM_COLS 1000

int data[NUM_ROWS][NUM_COLS];
int results[NUM_ROWS][NUM_COLS];
int row_locks[NUM_ROWS];
int col_locks[NUM_COLS];

void init_data() {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            data[i][j] = i * NUM_COLS + j;
        }
    }
}

void *thread_func(void *arg) {
    int tid = *(int *) arg;
    int start_row = tid * NUM_ROWS / NUM_THREADS;
    int end_row = (tid + 1) * NUM_ROWS / NUM_THREADS - 1;

    int i, j;
    for (i = start_row; i <= end_row; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            pthread_mutex_lock(&row_locks[i]);
            pthread_mutex_lock(&col_locks[j]);

            results[i][j] = data[i][j] * 2;

            pthread_mutex_unlock(&col_locks[j]);
            pthread_mutex_unlock(&row_locks[i]);
        }
    }

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];

    init_data();

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%d ", results[i][j]);
        }
        printf("\n");
    }

    return 0;
}