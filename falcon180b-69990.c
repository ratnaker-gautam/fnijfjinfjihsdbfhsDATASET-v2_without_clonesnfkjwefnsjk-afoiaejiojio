//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to find the index of the element in the bucket
int findIndex(int* bucket, int size, int element) {
    for (int i = 0; i < size; i++) {
        if (bucket[i] == element) {
            return i;
        }
    }
    return -1;
}

// Function to implement bucket sort
void bucketSort(int* arr, int size) {
    int bucket[MAX_SIZE];

    // Initialize all the buckets as empty
    for (int i = 0; i < MAX_SIZE; i++) {
        bucket[i] = -1;
    }

    // Place each element in the bucket
    for (int i = 0; i < size; i++) {
        int index = arr[i] % MAX_SIZE;
        if (bucket[index] == -1) {
            bucket[index] = i;
        } else {
            int j = findIndex(bucket, MAX_SIZE, arr[i]);
            swap(&arr[i], &arr[j]);
            bucket[index] = i;
        }
    }

    // Copy the elements back to the original array
    for (int i = 0; i < size; i++) {
        int index = arr[i] % MAX_SIZE;
        if (bucket[index]!= -1) {
            arr[i] = arr[bucket[index]];
            bucket[index] = -1;
        }
    }
}

int main() {
    int arr[] = { 7, 1, 10, 2, 8, 6, 9, 3, 4, 5 };
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, size);

    printf("\nSorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}