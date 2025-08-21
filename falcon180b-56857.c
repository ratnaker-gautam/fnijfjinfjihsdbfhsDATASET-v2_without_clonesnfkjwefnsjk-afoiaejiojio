//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_SAMPLES 10000000

typedef struct {
    int id;
    int sum;
} thread_data_t;

void *sum_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int sum = 0;
    int i;

    for (i = data->id * NUM_SAMPLES / NUM_THREADS; i < (data->id + 1) * NUM_SAMPLES / NUM_THREADS; i++) {
        sum += i * i;
    }

    data->sum = sum;

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int total_sum = 0;
    double start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].sum = 0;
    }

    start_time = clock();

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    end_time = clock();

    printf("Total sum: %d\n", total_sum);
    printf("Time taken: %lf seconds\n", (double) (end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}