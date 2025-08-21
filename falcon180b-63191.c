//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_ELEMENTS 10000000

typedef struct {
    int start;
    int end;
} thread_data;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int start = thread_id * NUM_ELEMENTS / NUM_THREADS;
    int end = (thread_id + 1) * NUM_ELEMENTS / NUM_THREADS;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += i;
    }

    pthread_exit((void *) sum);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    int rc;
    int i;
    int total_sum = 0;
    struct timespec start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        rc = pthread_create(&threads[i], NULL, thread_func, (void *) &ids[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], (void **) &total_sum);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    clock_gettime(CLOCK_REALTIME, &start_time);
    for (i = 0; i < NUM_ELEMENTS; i++) {
        total_sum += i;
    }
    clock_gettime(CLOCK_REALTIME, &end_time);

    double elapsed_time = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_nsec - start_time.tv_nsec) / 1000000000.0;

    printf("Total sum: %d\n", total_sum);
    printf("Elapsed time: %lf seconds\n", elapsed_time);

    return 0;
}