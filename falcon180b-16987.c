//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
} ThreadData;

void *sum_thread(void *data) {
    ThreadData *thread_data = data;
    int start = thread_data->start;
    int end = thread_data->end;
    int sum = 0;
    for (int i = start; i <= end; i++) {
        sum += i;
    }
    return (void *)sum;
}

int main() {
    int size = MAX_SIZE;
    int num_threads = MAX_THREADS;
    int chunk_size = size / num_threads;
    int remainder = size % num_threads;
    pthread_t threads[num_threads];
    ThreadData thread_data[num_threads];

    srand(time(NULL));
    int *data = malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 100;
    }

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == num_threads - 1)? size : (i + 1) * chunk_size - 1;
        pthread_create(&threads[i], NULL, sum_thread, &thread_data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], (void **)&thread_data[i].end);
    }

    int total_sum = 0;
    for (int i = 0; i < num_threads; i++) {
        total_sum += *(int *)thread_data[i].end;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}