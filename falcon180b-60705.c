//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    int *data = arg;
    int sum = 0;

    for (int i = data[0]; i <= data[1]; i++) {
        sum += i * i;
    }

    return (void *)sum;
}

int main() {
    int size = MAX_SIZE / NUM_THREADS;
    int num_threads = NUM_THREADS;
    int *data = malloc(MAX_SIZE * sizeof(int));
    int *results = malloc(num_threads * sizeof(int));
    pthread_t threads[num_threads];
    thread_data_t thread_data[num_threads];

    srand(time(NULL));

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].start = i * size;
        thread_data[i].end = (i == num_threads - 1)? MAX_SIZE : (i + 1) * size;
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], &results[i]);
    }

    int total_sum = 0;
    for (int i = 0; i < num_threads; i++) {
        total_sum += results[i];
    }

    printf("Total sum: %d\n", total_sum);

    free(data);
    free(results);
    return 0;
}