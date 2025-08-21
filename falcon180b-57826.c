//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

typedef struct {
    int thread_id;
    int sum;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = 0; i < 1000000; i++) {
        data->sum += i;
    }

    printf("Thread %d finished with sum %d\n", data->thread_id, data->sum);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i, rc;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].sum = 0;

        rc = pthread_create(&threads[i], NULL, thread_function, &data[i]);
        if (rc) {
            printf("Error: unable to create thread %d, %d\n", i + 1, rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join with thread %d, %d\n", i + 1, rc);
            exit(-1);
        }
    }

    return 0;
}