//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <math.h>

#define MAX_SIZE 10000000
#define MAX_THREADS 16

typedef struct {
    int start;
    int end;
} ThreadData;

void *runner(void *arg) {
    int thread_id = *(int *) arg;
    ThreadData *data = (ThreadData *) malloc(sizeof(ThreadData));
    data->start = thread_id * (MAX_SIZE / MAX_THREADS);
    data->end = (thread_id + 1) * (MAX_SIZE / MAX_THREADS) - 1;

    int sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }

    pthread_exit(0);
}

int main() {
    clock_t start, end;
    double cpu_time_used;

    start = clock();

    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, runner, &thread_ids[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("CPU Time used: %lf seconds\n", cpu_time_used);

    return 0;
}