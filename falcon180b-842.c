//Falcon-180B DATASET v1.0 Category: Sorting ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define NUM_THREADS 4
#define NUM_ELEMENTS 50000

typedef struct {
    int *data;
    int size;
} thread_data_t;

void *thread_sort(void *param);

int main() {
    int *data = (int *)malloc(NUM_ELEMENTS * sizeof(int));
    if (data == NULL) {
        printf("Error: Memory could not be allocated.\n");
        exit(1);
    }

    // Initialize data with random values
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        data[i] = rand() % 100;
    }

    // Divide data into chunks for each thread
    thread_data_t *thread_data = (thread_data_t *)malloc(NUM_THREADS * sizeof(thread_data_t));
    if (thread_data == NULL) {
        printf("Error: Memory could not be allocated.\n");
        exit(1);
    }

    int chunk_size = NUM_ELEMENTS / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].data = &data[i * chunk_size];
        thread_data[i].size = chunk_size;
    }

    // Create threads and sort data
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_sort, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print sorted data
    printf("Sorted data:\n");
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free(data);
    free(thread_data);

    return 0;
}

void *thread_sort(void *param) {
    thread_data_t *thread_data = (thread_data_t *)param;
    int *data = thread_data->data;
    int size = thread_data->size;

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (data[j] > data[j + 1]) {
                int temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }

    return NULL;
}