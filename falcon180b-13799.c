//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *sum_thread(void *arg) {
    ThreadData *data = arg;
    int sum = 0;

    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }

    pthread_exit((void *)sum);
}

int main() {
    int num_elements = 1000000;
    int num_threads = NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    for (int i = 0; i < num_threads; i++) {
        data[i].id = i + 1;
        data[i].start = i * num_elements / num_threads;
        data[i].end = (i == num_threads - 1)? num_elements : (i + 1) * num_elements / num_threads;

        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    int total_sum = 0;

    for (int i = 0; i < num_threads; i++) {
        void *result;
        pthread_join(threads[i], &result);
        total_sum += *(int *) result;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}