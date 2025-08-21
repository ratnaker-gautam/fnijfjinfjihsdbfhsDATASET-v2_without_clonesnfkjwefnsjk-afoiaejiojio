//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE 100000

typedef struct {
    int id;
    int sum;
} thread_data_t;

void *sum_thread(void *arg) {
    int i, sum = 0;
    thread_data_t *data = (thread_data_t *) arg;

    for (i = 1; i <= 1000000; i++) {
        sum += i;
    }

    data->sum = sum;

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i, rc;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].sum = 0;

        rc = pthread_create(&threads[i], NULL, sum_thread, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("Total sum: %d\n", data[0].sum);

    return 0;
}