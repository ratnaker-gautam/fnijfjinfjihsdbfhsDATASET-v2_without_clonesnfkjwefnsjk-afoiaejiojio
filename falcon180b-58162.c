//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_DATA 100

typedef struct {
    int id;
    int data;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    printf("Thread %d started with data %d\n", data->id, data->data);
    sleep(1);
    printf("Thread %d finished with data %d\n", data->id, data->data);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_DATA];
    int i, j, rc;

    srand(time(NULL));

    // Fill data with random values
    for (i = 0; i < MAX_DATA; i++) {
        data[i].id = i;
        data[i].data = rand() % 100;
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}