//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 16

typedef struct {
    int thread_id;
    int num_iterations;
    int sum;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = 0; i < data->num_iterations; i++) {
        data->sum += i;
    }

    pthread_exit(0);
}

int main(int argc, char *argv[]) {
    int num_threads, num_iterations, i;
    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t thread_data[MAX_NUM_THREADS];
    int sum = 0;

    srand(time(NULL));
    num_threads = rand() % MAX_NUM_THREADS + 1;
    num_iterations = rand() % 1000 + 1;

    printf("Creating %d threads to perform %d iterations each...\n", num_threads, num_iterations);

    for (i = 0; i < num_threads; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num_iterations = num_iterations;
        thread_data[i].sum = 0;

        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
        sum += thread_data[i].sum;
    }

    printf("Total sum: %d\n", sum);

    return 0;
}