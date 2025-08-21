//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define ROWS 20
#define COLS 50

int matrix[ROWS][COLS];
pthread_mutex_t lock;

void *thread_func(void *arg) {
    int tid = *(int *)arg;
    for (int i = tid; i < ROWS; i += 2) {
        pthread_mutex_lock(&lock);
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = tid;
            usleep(1000);
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    pthread_t threads[4];
    int thread_ids[4];

    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < 4; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    pthread_mutex_destroy(&lock);

    return 0;
}