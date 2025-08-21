//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

// Shared array
int array[ARRAY_SIZE];

// Structure to hold thread data
typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} ThreadData;

// Function to fill the array with random numbers
void fill_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

// Function to perform quicksort on a segment of the array
void quicksort(int *arr, int left, int right) {
    if (left < right) {
        int pivot = arr[right];
        int i = left - 1;
        for (int j = left; j < right; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[right];
        arr[right] = temp;
        int pivotIndex = i + 1;
        
        quicksort(arr, left, pivotIndex - 1);
        quicksort(arr, pivotIndex + 1, right);
    }
}

// Thread function to sort part of the array
void *thread_sort(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    quicksort(array, data->start_index, data->end_index);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int segment_size = ARRAY_SIZE / NUM_THREADS;
    
    // Fill the array with random numbers
    fill_array();
    
    // Create threads to sort segments of the array
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].start_index = i * segment_size;
        if (i == NUM_THREADS - 1) {
            thread_data[i].end_index = ARRAY_SIZE - 1; // last thread takes the remainder
        } else {
            thread_data[i].end_index = (i + 1) * segment_size - 1;
        }
        pthread_create(&threads[i], NULL, thread_sort, (void *)&thread_data[i]);
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Combine sorted array segments
    int *sorted_array = (int *)malloc(sizeof(int) * ARRAY_SIZE);
    int current_index = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        int start = thread_data[i].start_index;
        int end = thread_data[i].end_index;
        for (int j = start; j <= end; j++) {
            sorted_array[current_index++] = array[j];
        }
    }
    
    // Final sort of the combined array
    quicksort(sorted_array, 0, ARRAY_SIZE - 1);
    
    // Print a portion of the sorted array
    printf("Sorted Array (first 10 elements):\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", sorted_array[i]);
    }
    printf("\n");
    
    // Clean up
    free(sorted_array);
    return 0;
}