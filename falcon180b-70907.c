//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000000
#define MAX_THREADS 10

long long int shared_array[MAX_SIZE];

struct thread_data {
    int thread_id;
    int start;
    int end;
};

void *runner(void *param) {
    struct thread_data *data = (struct thread_data*) param;
    int i;

    for (i = data->start; i <= data->end; i++) {
        shared_array[i] = i;
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    int i;
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];

    srand(time(NULL));

    // Initialize shared array
    for (i = 0; i < MAX_SIZE; i++) {
        shared_array[i] = 0;
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i;
        data[i].start = i * MAX_SIZE / MAX_THREADS;
        data[i].end = (i + 1) * MAX_SIZE / MAX_THREADS - 1;

        pthread_create(&threads[i], NULL, runner, (void*) &data[i]);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Verify results
    for (i = 0; i < MAX_SIZE; i++) {
        if (shared_array[i]!= i) {
            printf("Error: shared_array[%d] = %lld\n", i, shared_array[i]);
            exit(1);
        }
    }

    printf("Benchmark completed successfully!\n");

    return 0;
}