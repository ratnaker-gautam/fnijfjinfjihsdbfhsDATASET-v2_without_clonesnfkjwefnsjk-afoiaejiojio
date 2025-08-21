//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

struct thread_data {
    int thread_id;
    int *shared_data;
};

void *thread_function(void *arg) {
    struct thread_data *data = arg;
    int thread_id = data->thread_id;
    int *shared_data = data->shared_data;

    for (int i = 0; i < 1000000; i++) {
        (*shared_data)++;
    }

    printf("Thread %d completed 1 million iterations\n", thread_id);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int shared_data = 0;
    int rc;
    struct thread_data thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].shared_data = &shared_data;

        rc = pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("All threads have completed execution\n");

    return 0;
}