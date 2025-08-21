//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define STACK_SIZE 1024

typedef struct {
    pthread_t thread_id;
    int thread_num;
    int sum;
} thread_data_t;

void *sum_thread(void *arg) {
    int i, j;
    thread_data_t *data = (thread_data_t *) arg;
    data->sum = 0;

    for (i = 0; i < 100000; i++) {
        for (j = 0; j < 100; j++) {
            data->sum += i * j;
        }
    }

    printf("Thread %d calculated sum: %d\n", data->thread_num, data->sum);
    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i, rc;

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].thread_num = i + 1;
        data[i].sum = 0;
        rc = pthread_create(&threads[i], NULL, sum_thread, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}