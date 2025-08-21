//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100
#define RANGE 100

// Function to generate random numbers
void generateRandom(int arr[], int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % RANGE;
    }
}

// Function to sort an array using bucket sort
void bucketSort(int arr[], int size) {
    int buckets[RANGE];
    for (int i = 0; i < RANGE; i++) {
        buckets[i] = 0;
    }

    for (int i = 0; i < size; i++) {
        buckets[arr[i]]++;
    }

    int index = 0;
    for (int i = 0; i < RANGE; i++) {
        for (int j = 0; j < buckets[i]; j++) {
            arr[index] = i;
            index++;
        }
    }
}

// Function to print an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[MAX];

    // Generate random numbers
    generateRandom(arr, MAX);

    // Print unsorted array
    printf("Unsorted array:\n");
    printArray(arr, MAX);

    // Sort the array
    bucketSort(arr, MAX);

    // Print sorted array
    printf("Sorted array:\n");
    printArray(arr, MAX);

    return 0;
}