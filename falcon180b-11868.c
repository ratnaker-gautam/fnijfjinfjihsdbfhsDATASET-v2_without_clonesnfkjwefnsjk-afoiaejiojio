//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_OPERATIONS 1000000

int shared_data[NUM_THREADS];

void *thread_function(void *param) {
    int thread_id = *(int *) param;
    int i;

    for (i = 0; i < NUM_OPERATIONS; i++) {
        shared_data[thread_id]++;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    struct timespec start_time, end_time;

    for (i = 0; i < NUM_THREADS; i++) {
        shared_data[i] = 0;
    }

    clock_gettime(CLOCK_REALTIME, &start_time);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_REALTIME, &end_time);

    printf("Total time taken: %lu seconds and %lu nanoseconds\n",
           (unsigned long) end_time.tv_sec - (unsigned long) start_time.tv_sec,
           (unsigned long) end_time.tv_nsec - (unsigned long) start_time.tv_nsec);

    for (i = 0; i < NUM_THREADS; i++) {
        printf("Shared data for thread %d: %d\n", i, shared_data[i]);
    }

    return 0;
}