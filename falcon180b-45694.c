//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int start;
    int end;
    double result;
} thread_data;

void *runner(void *arg) {
    thread_data *data = (thread_data *) arg;
    int i;
    for (i = data->start; i < data->end; i++) {
        data->result += sin(i) * cos(i);
    }
    return NULL;
}

int main() {
    int i, j, max_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];
    double total_time;
    struct timespec start_time, end_time;

    srand(time(NULL));
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].start = rand() % SIZE;
        data[i].end = data[i].start + SIZE / max_threads;
    }

    clock_gettime(CLOCK_REALTIME, &start_time);
    for (i = 0; i < max_threads; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }
    for (i = 0; i < max_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    clock_gettime(CLOCK_REALTIME, &end_time);

    total_time = (end_time.tv_sec - start_time.tv_sec) * 1000.0 +
        (end_time.tv_nsec - start_time.tv_nsec) / 1000000.0;

    printf("Total time: %lf ms\n", total_time);
    return 0;
}