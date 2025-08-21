//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

typedef struct {
    int id;
    int sum;
} thread_data_t;

void *sum_thread(void *arg) {
    int i, n = 1000000;
    thread_data_t *data = (thread_data_t *) arg;

    for (i = 0; i < n; i++) {
        data->sum += i;
    }

    printf("Thread %d completed summing. Sum: %d\n", data->id, data->sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;
    thread_data_t data[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].sum = 0;

        rc = pthread_create(&threads[i], NULL, sum_thread, (void *) &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}