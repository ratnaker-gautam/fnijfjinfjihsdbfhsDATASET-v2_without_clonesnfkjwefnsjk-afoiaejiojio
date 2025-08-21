//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    char name[10];
    int id;
} thread_data_t;

void *thread_func(void *param) {
    thread_data_t *data = (thread_data_t *)param;
    printf("Thread %d started: %s\n", data->id, data->name);

    // Do some work here...

    printf("Thread %d finished: %s\n", data->id, data->name);
    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS] = {
        {"Thread 1", 1},
        {"Thread 2", 2},
        {"Thread 3", 3},
        {"Thread 4", 4}
    };

    int rc;
    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (rc) {
            printf("Error: unable to create thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    printf("Main thread finished.\n");
    return 0;
}