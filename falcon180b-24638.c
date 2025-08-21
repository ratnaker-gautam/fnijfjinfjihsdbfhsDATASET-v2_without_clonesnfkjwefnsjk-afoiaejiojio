//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_NUM_THREADS 8
#define MAX_NUM_OPERATIONS 10000000

typedef struct {
    int id;
    int result;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;
    for (i = 0; i < MAX_NUM_OPERATIONS; i++) {
        data->result += i * i;
    }
    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t data[MAX_NUM_THREADS];
    int i, j;
    struct timespec start_time, end_time;

    for (i = 0; i < MAX_NUM_THREADS; i++) {
        data[i].id = i;
        pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
    }

    for (i = 0; i < MAX_NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_REALTIME, &start_time);
    for (i = 0; i < MAX_NUM_THREADS; i++) {
        for (j = 0; j < MAX_NUM_OPERATIONS; j++) {
            data[i].result += j * j;
        }
    }
    clock_gettime(CLOCK_REALTIME, &end_time);

    printf("Total time taken: %ld seconds, %ld nanoseconds\n", end_time.tv_sec - start_time.tv_sec, end_time.tv_nsec - start_time.tv_nsec);

    return 0;
}