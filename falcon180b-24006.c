//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10

struct thread_data {
    int thread_id;
    int priority;
};

void *thread_function(void *arg) {
    struct thread_data *data = arg;
    int thread_id = data->thread_id;
    int priority = data->priority;

    printf("Thread %d started with priority %d\n", thread_id, priority);

    // Simulate some work
    for (int i = 0; i < 1000000; i++) {
        for (int j = 0; j < 1000000; j++) {
            int k = i * j;
        }
    }

    printf("Thread %d finished with priority %d\n", thread_id, priority);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].priority = i * 10;

        int rc = pthread_create(&threads[i], NULL, thread_function, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        int rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}