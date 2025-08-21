//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000
#define THREADS 4

typedef struct {
    int start;
    int end;
} thread_data;

void *runner(void *arg) {
    thread_data *data = arg;
    int i;

    for (i = data->start; i < data->end; i++) {
        double x = i / (double)MAX_SIZE;
        double y = sin(x * M_PI);
        printf("%.6f\n", y);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[THREADS];
    int i, chunk_size;
    double start_time, end_time;
    thread_data data[THREADS];

    srand(time(NULL));

    for (i = 0; i < THREADS; i++) {
        data[i].start = i * MAX_SIZE / THREADS;
        data[i].end = (i + 1) * MAX_SIZE / THREADS;
    }

    start_time = clock();

    for (i = 0; i < THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    end_time = clock();

    printf("Time taken: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}