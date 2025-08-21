//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ELEMENTS 10000

// Define the structure for passing data to threads
typedef struct {
    int index;
    int *array;
} thread_data;

// Function to be executed by each thread
void *bucket_sort(void *arg) {
    thread_data *data = (thread_data *) arg;
    int index = data->index;
    int *array = data->array;

    // Sort the assigned portion of the array using bucket sort algorithm
    for (int i = 0; i < index; i++) {
        int bucket = array[i] / MAX_ELEMENTS;
        array[i] = 0;
        for (int j = 0; j < index; j++) {
            if (array[j] == bucket && j > i) {
                array[j] = 0;
            }
        }
    }

    // Merge the sorted portions of the array
    for (int i = 0; i < index; i++) {
        int bucket = array[i] / MAX_ELEMENTS;
        for (int j = i + 1; j < index; j++) {
            if (array[j] == bucket) {
                array[i] += array[j];
                array[j] = 0;
            }
        }
    }

    pthread_exit(0);
}

// Function to create threads and execute bucket sort algorithm
int main() {
    int array[MAX_ELEMENTS];
    int num_elements = 0;

    // Fill the array with random numbers
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        array[i] = rand() % 100;
        if (num_elements < MAX_ELEMENTS) {
            num_elements++;
        }
    }

    // Create threads and execute bucket sort algorithm
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];
    int bucket_size = MAX_ELEMENTS / MAX_THREADS;
    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].index = i * bucket_size;
        data[i].array = array;
        pthread_create(&threads[i], NULL, bucket_sort, &data[i]);
    }

    // Join threads and print sorted array
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}