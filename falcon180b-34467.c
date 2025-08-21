//Falcon-180B DATASET v1.0 Category: Educational ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_VALUE 100000

int shared_value = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *thread_func(void *arg) {
    int id = *(int *) arg;
    int value = 0;

    printf("Thread %d started\n", id);

    for (int i = 0; i < MAX_VALUE; i++) {
        pthread_mutex_lock(&mutex);
        value += shared_value;
        shared_value += 5;
        printf("Thread %d incremented shared value to %d\n", id, shared_value);
        pthread_mutex_unlock(&mutex);
        usleep(100000);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    int rc;

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        rc = pthread_create(&threads[i], NULL, thread_func, &ids[i]);
        if (rc) {
            printf("Error: Unable to create thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}