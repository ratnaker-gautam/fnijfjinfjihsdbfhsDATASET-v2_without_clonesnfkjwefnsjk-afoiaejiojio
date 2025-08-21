//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000 // Maximum size of the array

// Function to generate a random number between min and max
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to swap two elements in an array
void swap(int* arr, int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort the array using bucket sort
void bucketSort(int* arr, int size) {
    int max = arr[0];
    int min = arr[0];

    // Find the maximum and minimum values in the array
    for (int i = 0; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    // Calculate the range of the array
    int range = max - min;

    // Create an array of empty buckets
    int* buckets = malloc(range * sizeof(int));
    for (int i = 0; i < range; i++) {
        buckets[i] = 0;
    }

    // Place each element in the correct bucket
    for (int i = 0; i < size; i++) {
        int bucketIndex = (arr[i] - min) / range;
        buckets[bucketIndex]++;
    }

    // Place the elements back in the original array in sorted order
    int index = 0;
    for (int i = 0; i < range; i++) {
        for (int j = 0; j < buckets[i]; j++) {
            arr[index++] = min + i * range;
        }
    }

    free(buckets);
}

// Function to print the contents of an array
void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Initialize the array with random numbers
    int arr[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = randInt(1, 1000);
    }

    // Sort the array using bucket sort
    bucketSort(arr, MAX_SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    printArray(arr, MAX_SIZE);

    return 0;
}