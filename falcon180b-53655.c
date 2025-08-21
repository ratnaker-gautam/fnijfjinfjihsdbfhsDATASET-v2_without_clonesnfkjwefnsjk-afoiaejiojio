//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THREADS 100
#define MAX_ITERATIONS 1000000

typedef struct {
    int id;
    int start_iteration;
    int end_iteration;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    for (int i = data->start_iteration; i <= data->end_iteration; i++) {
        int sum = 0;
        for (int j = 0; j < 100000; j++) {
            sum += i * j;
        }
    }
    return NULL;
}

int main() {
    clock_t start_time, end_time;
    double elapsed_time;

    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    thread_data_t thread_data[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].id = i;
        thread_data[i].start_iteration = i * MAX_ITERATIONS / num_threads;
        thread_data[i].end_iteration = (i + 1) * MAX_ITERATIONS / num_threads;
    }

    start_time = clock();

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    end_time = clock();
    elapsed_time = (double) (end_time - start_time) / CLOCKS_PER_SEC;

    printf("Elapsed time: %f seconds\n", elapsed_time);

    return 0;
}