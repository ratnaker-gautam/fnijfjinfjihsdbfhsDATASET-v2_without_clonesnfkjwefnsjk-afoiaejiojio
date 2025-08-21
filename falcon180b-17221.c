//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define NUM_ROWS 10

int shared_data[NUM_ROWS];
int row_locks[NUM_ROWS];

void init_shared_data() {
    for (int i = 0; i < NUM_ROWS; i++) {
        shared_data[i] = 0;
        row_locks[i] = 0;
    }
}

void *thread_func(void *arg) {
    int tid = *(int *) arg;
    int lock_row = tid % NUM_ROWS;
    int lock_count = 0;

    while (lock_count < 5) {
        if (pthread_mutex_trylock(&row_locks[lock_row]) == 0) {
            lock_count++;
            shared_data[lock_row]++;
            printf("Thread %d locked row %d and incremented its value to %d\n", tid, lock_row, shared_data[lock_row]);
            pthread_mutex_unlock(&row_locks[lock_row]);
        } else {
            printf("Thread %d failed to lock row %d\n", tid, lock_row);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int tids[NUM_THREADS];

    init_shared_data();

    for (int i = 0; i < NUM_THREADS; i++) {
        tids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &tids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}