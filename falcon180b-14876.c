//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 8

typedef struct thread_data {
    int thread_id;
    int num_iterations;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = 0; i < data->num_iterations; i++) {
        // Do some computationally expensive work here
        int j;
        for (j = 0; j < 1000000; j++) {
            int k = j + i;
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    int num_threads;
    int num_iterations;
    int i;

    if (argc!= 3) {
        printf("Usage: %s <num_threads> <num_iterations>\n", argv[0]);
        return 1;
    }

    num_threads = atoi(argv[1]);
    num_iterations = atoi(argv[2]);

    if (num_threads <= 0 || num_threads > MAX_NUM_THREADS) {
        printf("Invalid number of threads\n");
        return 1;
    }

    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t data[MAX_NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < num_threads; i++) {
        data[i].thread_id = i;
        data[i].num_iterations = num_iterations;

        if (pthread_create(&threads[i], NULL, thread_function, &data[i])!= 0) {
            printf("Error creating thread\n");
            return 1;
        }
    }

    for (i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            printf("Error joining thread\n");
            return 1;
        }
    }

    printf("Done\n");
    return 0;
}