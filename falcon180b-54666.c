//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000
#define MAX_THREADS 16

typedef struct {
    int start;
    int end;
} ThreadRange;

void* thread_func(void* arg) {
    ThreadRange* range = (ThreadRange*) arg;
    int i;
    for (i = range->start; i <= range->end; i++) {
        if (i % 2 == 0) {
            printf("%d even\n", i);
        } else {
            printf("%d odd\n", i);
        }
    }
    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    ThreadRange ranges[MAX_THREADS];
    time_t start_time, end_time;

    // Initialize thread ranges
    for (i = 0; i < MAX_THREADS; i++) {
        ranges[i].start = i * N / MAX_THREADS;
        ranges[i].end = (i + 1) * N / MAX_THREADS;
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ranges[i]);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print elapsed time
    time(&start_time);
    time(&end_time);
    printf("Elapsed time: %ld seconds\n", end_time - start_time);

    return 0;
}