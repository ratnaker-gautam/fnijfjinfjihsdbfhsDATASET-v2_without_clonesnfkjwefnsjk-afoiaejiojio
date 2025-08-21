//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

typedef struct {
    int id;
    char *name;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;

    printf("Thread %d (%s) started\n", data->id, data->name);
    sleep(1);
    printf("Thread %d (%s) finished\n", data->id, data->name);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS] = {
        {1, "Thread 1"},
        {2, "Thread 2"},
        {3, "Thread 3"},
        {4, "Thread 4"},
        {5, "Thread 5"}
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

    return 0;
}