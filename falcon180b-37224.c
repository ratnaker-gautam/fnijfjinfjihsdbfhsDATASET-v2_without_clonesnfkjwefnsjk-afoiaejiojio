//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000
#define ARRAY_SIZE 10000000

int shared_array[ARRAY_SIZE];

void init_array(void) {
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        shared_array[i] = i;
    }
}

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int start_index = thread_id * ARRAY_SIZE / NUM_THREADS;
    int end_index = (thread_id + 1) * ARRAY_SIZE / NUM_THREADS;
    int i;

    for (i = start_index; i < end_index; i++) {
        shared_array[i] += 1;
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[NUM_THREADS];
    int i;
    struct timeval start_time, end_time;

    init_array();

    gettimeofday(&start_time, NULL);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    gettimeofday(&end_time, NULL);

    printf("Time taken: %ld us\n", end_time.tv_usec - start_time.tv_usec);

    return 0;
}