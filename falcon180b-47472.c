//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define BUCKET_SIZE 10

// Function to generate random numbers between min and max
int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print the contents of an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bucket sort
void bucketSort(int arr[], int size) {
    int *buckets[BUCKET_SIZE];

    // Initialize the buckets with -1, indicating they are empty
    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (int *) malloc(sizeof(int));
        *buckets[i] = -1;
    }

    // Place each element in its respective bucket
    for (int i = 0; i < size; i++) {
        int bucketIndex = arr[i] / BUCKET_SIZE;
        int *bucket = buckets[bucketIndex];
        while (*bucket!= -1) {
            bucket++;
        }
        *bucket = i;
    }

    // Sort each bucket using insertion sort
    for (int i = 0; i < BUCKET_SIZE; i++) {
        int *bucket = buckets[i];
        if (*bucket!= -1) {
            int index = *bucket;
            int value = arr[index];
            arr[index] = -1;
            int j = index;
            while (j >= 0 && arr[j] < value) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = value;
        }
    }
}

int main() {
    srand(time(NULL));

    // Generate an array of random integers
    int arr[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = generateRandomNumber(0, MAX_SIZE);
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    printArray(arr, MAX_SIZE);

    // Perform bucket sort
    bucketSort(arr, MAX_SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    printArray(arr, MAX_SIZE);

    return 0;
}