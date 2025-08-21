//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4
#define THREAD_STACK_SIZE 1024

typedef struct {
    int start;
    int end;
} range_t;

void *search_thread(void *data) {
    range_t *range = (range_t *) data;
    int target = 42; // Replace with your target value
    int i;

    for (i = range->start; i <= range->end; i++) {
        if (i == target) {
            printf("Found target value %d in range [%d, %d]\n", target, range->start, range->end);
            pthread_exit(0);
        }
    }

    printf("Target value %d not found in range [%d, %d]\n", target, range->start, range->end);
    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    range_t ranges[MAX_THREADS];
    int num_threads = 0;

    ranges[num_threads].start = 0;
    ranges[num_threads].end = 10;
    pthread_create(&threads[num_threads], NULL, search_thread, (void *) &ranges[num_threads]);
    num_threads++;

    ranges[num_threads].start = 11;
    ranges[num_threads].end = 20;
    pthread_create(&threads[num_threads], NULL, search_thread, (void *) &ranges[num_threads]);
    num_threads++;

    ranges[num_threads].start = 21;
    ranges[num_threads].end = 30;
    pthread_create(&threads[num_threads], NULL, search_thread, (void *) &ranges[num_threads]);
    num_threads++;

    ranges[num_threads].start = 31;
    ranges[num_threads].end = 40;
    pthread_create(&threads[num_threads], NULL, search_thread, (void *) &ranges[num_threads]);
    num_threads++;

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}