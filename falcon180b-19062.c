//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 1000000
#define MAX_NUM_THREADS 8

typedef struct {
    int id;
    double *data;
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *td = (thread_data_t *) arg;
    int id = td->id;
    double *data = td->data;
    int start = td->start;
    int end = td->end;

    for (int i = start; i < end; i++) {
        data[i] = sqrt(data[i]);
    }

    printf("Thread %d finished processing data.\n", id);
    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    int num_threads = 1;
    pthread_t threads[MAX_NUM_THREADS];

    if (argc > 1) {
        num_threads = atoi(argv[1]);
        if (num_threads > MAX_NUM_THREADS) {
            printf("Error: Too many threads requested.\n");
            return 1;
        }
    }

    double data[MAX_DATA_POINTS];
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        data[i] = i;
    }

    thread_data_t td[MAX_NUM_THREADS];
    for (int i = 0; i < num_threads; i++) {
        td[i].id = i;
        td[i].data = data;
        td[i].start = i * MAX_DATA_POINTS / num_threads;
        td[i].end = (i + 1) * MAX_DATA_POINTS / num_threads;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &td[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have finished processing data.\n");
    return 0;
}