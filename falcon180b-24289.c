//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
} ThreadRange;

void *sum_thread(void *arg) {
    ThreadRange *range = (ThreadRange *) arg;
    int sum = 0;
    for (int i = range->start; i <= range->end; i++) {
        sum += i;
    }
    return (void *) sum;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <number_of_threads>\n", argv[0]);
        return 1;
    }

    int num_threads = atoi(argv[1]);
    if (num_threads <= 0 || num_threads > MAX_THREADS) {
        printf("Invalid number of threads\n");
        return 1;
    }

    int max_size = MAX_SIZE / num_threads;
    int remainder = MAX_SIZE % num_threads;

    pthread_t threads[num_threads];
    ThreadRange ranges[num_threads];

    for (int i = 0; i < num_threads - 1; i++) {
        ranges[i].start = i * max_size + 1;
        ranges[i].end = (i + 1) * max_size;
    }

    ranges[num_threads - 1].start = (num_threads - 1) * max_size + 1;
    ranges[num_threads - 1].end = MAX_SIZE;

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &ranges[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        void *result;
        pthread_join(threads[i], &result);
        printf("Thread %d computed sum: %d\n", i + 1, *(int *) result);
    }

    return 0;
}