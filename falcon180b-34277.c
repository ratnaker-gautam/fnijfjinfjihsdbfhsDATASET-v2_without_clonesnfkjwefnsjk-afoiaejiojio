//Falcon-180B DATASET v1.0 Category: Sorting ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_ELEMENTS 1000

typedef struct {
    int start;
    int end;
    int *array;
} thread_data;

void *sort_thread(void *arg) {
    thread_data *data = (thread_data *) arg;
    int *array = data->array;
    int start = data->start;
    int end = data->end;

    for (int i = start; i < end; i++) {
        for (int j = i + 1; j < end; j++) {
            if (array[i] > array[j]) {
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }

    return NULL;
}

int main() {
    int array[MAX_ELEMENTS];
    int i;

    // Fill array with random numbers
    for (i = 0; i < MAX_ELEMENTS; i++) {
        array[i] = rand() % 100;
    }

    thread_data thread_data_array[NUM_THREADS];

    // Divide array into NUM_THREADS parts
    int part_size = MAX_ELEMENTS / NUM_THREADS;
    for (i = 0; i < NUM_THREADS; i++) {
        thread_data_array[i].start = i * part_size;
        thread_data_array[i].end = (i == NUM_THREADS - 1)? MAX_ELEMENTS : (i + 1) * part_size;
        thread_data_array[i].array = array;
    }

    // Create threads
    pthread_t thread_ids[NUM_THREADS];
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&thread_ids[i], NULL, sort_thread, &thread_data_array[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(thread_ids[i], NULL);
    }

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}