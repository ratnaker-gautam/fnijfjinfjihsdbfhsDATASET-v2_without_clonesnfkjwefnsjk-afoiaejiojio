//Falcon-180B DATASET v1.0 Category: Data mining ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_DATA_SIZE 10000
#define NUM_THREADS 4

typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} thread_data_t;

int data[MAX_DATA_SIZE];

void *thread_function(void *arg) {
    thread_data_t *thread_data = (thread_data_t *) arg;
    int sum = 0;
    for (int i = thread_data->start_index; i <= thread_data->end_index; i++) {
        sum += data[i];
    }
    printf("Thread %d computed sum: %d\n", thread_data->thread_id, sum);
    return NULL;
}

int main() {
    srand(time(0));

    for (int i = 0; i < MAX_DATA_SIZE; i++) {
        data[i] = rand() % 100;
    }

    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    int chunk_size = MAX_DATA_SIZE / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i == NUM_THREADS - 1)? MAX_DATA_SIZE - 1 : (i + 1) * chunk_size - 1;
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}