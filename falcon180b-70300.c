//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM_THREADS 100
#define MAX_NUM_OPERATIONS 1000000

typedef struct {
    int id;
    int result;
} ThreadData;

void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int num_operations = MAX_NUM_OPERATIONS / MAX_NUM_THREADS;
    int i;
    for (i = 0; i < num_operations; i++) {
        data->result += pow(i, 2);
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_NUM_THREADS];
    ThreadData data[MAX_NUM_THREADS];
    int i, ret;
    struct timespec start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < MAX_NUM_THREADS; i++) {
        data[i].id = i;
        data[i].result = 0;
    }

    clock_gettime(CLOCK_REALTIME, &start_time);

    for (i = 0; i < MAX_NUM_THREADS; i++) {
        ret = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (ret!= 0) {
            printf("Error creating thread %d\n", i);
            exit(1);
        }
    }

    for (i = 0; i < MAX_NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_REALTIME, &end_time);

    double elapsed_time = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_nsec - start_time.tv_nsec) / 1000000000.0;
    double operations_per_second = (double)MAX_NUM_OPERATIONS / elapsed_time;

    printf("Total time: %lf seconds\n", elapsed_time);
    printf("Operations per second: %lf\n", operations_per_second);

    return 0;
}