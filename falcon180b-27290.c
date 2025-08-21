//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM_THREADS 32
#define MAX_NUM_ITERATIONS 1000000
#define THREAD_STACK_SIZE (1024 * 1024)

typedef struct {
    int thread_id;
    int num_iterations;
    double *data;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int thread_id = data->thread_id;
    int num_iterations = data->num_iterations;
    double *data_ptr = data->data;

    for (int i = 0; i < num_iterations; i++) {
        double x = (double) i / num_iterations;
        double y = sin(x);
        data_ptr[i] = y;
    }

    return NULL;
}

int main() {
    int num_threads;
    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    if (num_threads > MAX_NUM_THREADS) {
        printf("Error: Number of threads cannot exceed %d\n", MAX_NUM_THREADS);
        return 1;
    }

    int num_iterations = MAX_NUM_ITERATIONS / num_threads;

    double *data = (double *) malloc(num_threads * num_iterations * sizeof(double));

    thread_data_t *thread_data = (thread_data_t *) malloc(num_threads * sizeof(thread_data_t));

    pthread_t threads[MAX_NUM_THREADS];

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num_iterations = num_iterations;
        thread_data[i].data = data + i * num_iterations;

        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(thread_data);
    free(data);

    printf("Done.\n");

    return 0;
}