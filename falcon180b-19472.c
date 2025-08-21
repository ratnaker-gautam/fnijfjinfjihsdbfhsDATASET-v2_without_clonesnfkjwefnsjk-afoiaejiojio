//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10000

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to insert an element in the correct position in the bucket
void insert(int* bucket, int element, int size) {
    int i = 0;
    while (i < size && bucket[i] < element) {
        i++;
    }
    swap(&bucket[i], &bucket[i + 1]);
}

// Function to perform bucket sort
void bucketSort(int* arr, int size) {
    int i;
    int* bucket[MAX_SIZE] = {0};

    // Place each element in the correct bucket
    for (i = 0; i < size; i++) {
        int index = arr[i] / (MAX_SIZE / size);
        insert(bucket[index], arr[i], size);
    }

    // Concatenate the sorted buckets to get the final sorted array
    int j = 0;
    for (i = 0; i < MAX_SIZE; i++) {
        while (bucket[i]!= 0) {
            arr[j++] = bucket[i];
        }
    }
}

// Function to print the array
void printArray(int* arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function
int main() {
    int i;
    int size;
    printf("Enter the size of the array: ");
    scanf("%d", &size);

    int* arr = (int*)malloc(size * sizeof(int));

    // Get elements from user
    printf("Enter the elements of the array:\n");
    for (i = 0; i < size; i++) {
        scanf("%d", &arr[i]);
    }

    // Perform bucket sort
    bucketSort(arr, size);

    // Print the sorted array
    printf("Sorted array:\n");
    printArray(arr, size);

    return 0;
}