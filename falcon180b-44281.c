//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000
#define MAX_THREADS 10

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void* thread_function(void* data) {
    ThreadData* thread_data = (ThreadData*) data;
    int start = thread_data->start;
    int end = thread_data->end;
    int id = thread_data->id;

    for (int i = start; i <= end; i++) {
        printf("Thread %d is working on element %d\n", id, i);
    }

    return NULL;
}

int main() {
    int num_threads = 5;
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    // Initialize random seed
    srand(time(NULL));

    // Generate random data
    int data[MAX_SIZE] = {0};
    for (int i = 0; i < MAX_SIZE; i++) {
        data[i] = rand() % 100;
    }

    // Divide work among threads
    int work_per_thread = MAX_SIZE / num_threads;
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].start = i * work_per_thread;
        thread_data[i].end = (i == num_threads - 1)? MAX_SIZE : (i + 1) * work_per_thread;
    }

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}