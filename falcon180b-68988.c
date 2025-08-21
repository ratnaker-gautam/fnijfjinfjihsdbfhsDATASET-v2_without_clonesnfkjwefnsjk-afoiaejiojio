//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

struct thread_data {
    int thread_id;
    int start_index;
    int end_index;
};

void* thread_func(void* arg) {
    struct thread_data* data = (struct thread_data*)arg;
    int thread_id = data->thread_id;
    int start_index = data->start_index;
    int end_index = data->end_index;

    int sum = 0;
    for (int i = start_index; i < end_index; i++) {
        sum += i;
    }

    printf("Thread %d finished with sum %d\n", thread_id, sum);
    pthread_exit(0);
}

int main() {
    int num_threads = NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    int chunk_size = MAX_SIZE / num_threads;

    for (int i = 0; i < num_threads; i++) {
        data[i].thread_id = i + 1;
        data[i].start_index = i * chunk_size;
        data[i].end_index = (i == num_threads - 1)? MAX_SIZE : (i + 1) * chunk_size;

        int rc = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}