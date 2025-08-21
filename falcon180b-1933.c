//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Function to create an array of random integers
int* createArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Memory error\n");
        exit(1);
    }

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_SIZE;
    }

    return arr;
}

// Function to print an array
void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to sort an array using bucket sort
void bucketSort(int* arr, int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    int bucketCount = max / 10 + 1;
    int* buckets = (int*)malloc(bucketCount * sizeof(int));

    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = 0;
    }

    for (int i = 0; i < size; i++) {
        int bucketIndex = arr[i] / 10;
        buckets[bucketIndex]++;
    }

    int index = 0;
    for (int i = 0; i < bucketCount; i++) {
        for (int j = 0; j < buckets[i]; j++) {
            arr[index++] = i * 10 + (j * 10);
        }
    }
}

// Main function
int main() {
    srand(time(0));

    int size = 50;
    int* arr = createArray(size);

    printf("Original array:\n");
    printArray(arr, size);

    bucketSort(arr, size);

    printf("Sorted array:\n");
    printArray(arr, size);

    free(arr);

    return 0;
}