//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define ARRAY_SIZE 100
#define NUM_THREADS 4

int array[ARRAY_SIZE];
int sortedArray[ARRAY_SIZE];

typedef struct {
    int startIdx;
    int endIdx;
} ThreadData;

void *threadSort(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int start = data->startIdx;
    int end = data->endIdx;
    
    // Simple bubble sort for demonstration purposes
    for (int i = start; i < end - 1; i++) {
        for (int j = start; j < end - (i - start) - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap array[j] and array[j + 1]
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    pthread_exit(NULL);
}

void merge(int low, int mid, int high) {
    int i = low;      // Starting index for left subarray
    int j = mid + 1; // Starting index for right subarray
    int k = low;     // Starting index to be merged
    while (i <= mid && j <= high) {
        if (array[i] <= array[j]) {
            sortedArray[k++] = array[i++];
        } else {
            sortedArray[k++] = array[j++];
        }
    }
    while (i <= mid) {
        sortedArray[k++] = array[i++];
    }
    
    while (j <= high) {
        sortedArray[k++] = array[j++];
    }
    
    for (i = low; i <= high; i++) {
        array[i] = sortedArray[i];
    }
}

void *threadMerge(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int mid = data->startIdx + (data->endIdx - data->startIdx) / 2;
    merge(data->startIdx, mid, data->endIdx - 1);
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];

    // Generate random numbers for the array
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }

    printf("Original array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Assign each thread to sort a portion of the array
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].startIdx = i * (ARRAY_SIZE / NUM_THREADS);
        threadData[i].endIdx = (i + 1) * (ARRAY_SIZE / NUM_THREADS);
        pthread_create(&threads[i], NULL, threadSort, (void *)&threadData[i]);
    }

    // Wait for all sorting threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Merge sorted segments
    int segmentSize = ARRAY_SIZE / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS - 1; i++) {
        threadData[i].startIdx = i * segmentSize;
        threadData[i].endIdx = (i + 1) * segmentSize;
        pthread_create(&threads[i], NULL, threadMerge, (void *)&threadData[i]);
    }
    
    // Wait for all merging threads to finish
    for (int i = 0; i < NUM_THREADS - 1; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Sorted array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}