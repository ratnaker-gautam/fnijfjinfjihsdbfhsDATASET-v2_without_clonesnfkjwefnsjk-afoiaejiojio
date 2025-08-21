//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 16
#define MAX_NUM_LOOPS 100000000

typedef struct {
    int id;
    int start;
    int end;
    int sum;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = data->start; i < data->end; i++) {
        data->sum += i;
    }

    pthread_exit(0);
}

int main(int argc, char *argv[]) {
    int num_threads = 4;
    pthread_t threads[MAX_NUM_THREADS];
    int i;
    int total_sum = 0;
    struct timespec start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < num_threads; i++) {
        thread_data_t data;
        data.id = i + 1;
        data.start = rand() % MAX_NUM_LOOPS;
        data.end = data.start + MAX_NUM_LOOPS / num_threads;
        data.sum = 0;

        pthread_create(&threads[i], NULL, thread_function, &data);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_REALTIME, &start_time);
    for (i = 0; i < num_threads; i++) {
        total_sum += ((thread_data_t *) malloc(sizeof(thread_data_t)))->sum;
    }
    clock_gettime(CLOCK_REALTIME, &end_time);

    double elapsed_time = (end_time.tv_sec - start_time.tv_sec) +
        (end_time.tv_nsec - start_time.tv_nsec) / 1000000000.0;

    printf("Total sum: %d\n", total_sum);
    printf("Elapsed time: %lf seconds\n", elapsed_time);

    return 0;
}