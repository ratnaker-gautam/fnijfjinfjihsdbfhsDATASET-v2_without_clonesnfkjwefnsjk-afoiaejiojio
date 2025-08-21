//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

typedef struct {
    int id;
    int result;
} thread_data_t;

void *do_work(void *arg) {
    thread_data_t *data = arg;
    int i;
    int sum = 0;

    for (i = 0; i < NUM_ITERATIONS; i++) {
        sum += i;
    }

    data->result = sum;

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i;
    int total_result = 0;
    double start_time, end_time;

    start_time = clock();

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        pthread_create(&threads[i], NULL, do_work, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_result += data[i].result;
    }

    end_time = clock();

    printf("Total result: %d\n", total_result);
    printf("Time taken: %.2f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}