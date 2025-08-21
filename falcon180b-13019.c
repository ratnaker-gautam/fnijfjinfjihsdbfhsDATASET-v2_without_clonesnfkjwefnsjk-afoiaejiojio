//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_ELEMENTS 1000

typedef struct {
    int start;
    int end;
} thread_data_t;

void *search_thread(void *arg) {
    int *array = (int *) arg;
    int target = 42;
    int thread_id = *(int *) arg;
    int start = thread_id * (MAX_ELEMENTS / NUM_THREADS);
    int end = (thread_id == NUM_THREADS - 1)? MAX_ELEMENTS : (thread_id + 1) * (MAX_ELEMENTS / NUM_THREADS);

    for (int i = start; i < end; i++) {
        if (array[i] == target) {
            printf("Thread %d found target at index %d\n", thread_id, i);
            pthread_exit(0);
        }
    }

    printf("Thread %d did not find target\n", thread_id);
    pthread_exit(0);
}

int main() {
    int array[MAX_ELEMENTS];
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        array[i] = i;
    }

    int target = 42;

    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].start = i * (MAX_ELEMENTS / NUM_THREADS);
        data[i].end = (i == NUM_THREADS - 1)? MAX_ELEMENTS : (i + 1) * (MAX_ELEMENTS / NUM_THREADS);
        pthread_create(&threads[i], NULL, search_thread, (void *) &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}