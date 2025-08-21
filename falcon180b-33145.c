//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
    int sum;
} thread_data;

void *sum_thread(void *arg) {
    thread_data *data = (thread_data *) arg;
    int sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }
    data->sum = sum;
    return NULL;
}

int main() {
    int num_ints = 1000000;
    int *ints = (int *) malloc(num_ints * sizeof(int));
    for (int i = 0; i < num_ints; i++) {
        ints[i] = i;
    }

    thread_data threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        threads[i].id = i;
        threads[i].start = i * num_ints / NUM_THREADS;
        threads[i].end = (i + 1) * num_ints / NUM_THREADS - 1;
        threads[i].sum = 0;
    }

    pthread_t threads_id[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads_id[i], NULL, sum_thread, &threads[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads_id[i], NULL);
    }

    int total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += threads[i].sum;
    }

    printf("Total sum: %d\n", total_sum);

    free(ints);
    return 0;
}