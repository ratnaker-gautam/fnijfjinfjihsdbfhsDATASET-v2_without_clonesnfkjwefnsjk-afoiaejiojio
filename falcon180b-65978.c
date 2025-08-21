//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000

// Function to generate random integers between 0 and 999
int randInt() {
    return rand() % MAX;
}

// Function to print an array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    // Create n empty buckets
    int *buckets[MAX];
    for (int i = 0; i < MAX; i++) {
        buckets[i] = NULL;
    }

    // Place each element in its bucket
    for (int i = 0; i < n; i++) {
        int bucketIndex = arr[i] / 10;
        if (buckets[bucketIndex] == NULL) {
            buckets[bucketIndex] = malloc(sizeof(int));
        }
        int *bucket = buckets[bucketIndex];
        int j = 0;
        while (bucket[j]!= -1) {
            j++;
        }
        bucket[j] = arr[i];
    }

    // Concatenate the sorted buckets
    int index = 0;
    for (int i = 0; i < MAX; i++) {
        if (buckets[i]!= NULL) {
            for (int j = 0; j < buckets[i][0]; j++) {
                arr[index++] = buckets[i][j];
            }
            free(buckets[i]);
            buckets[i] = NULL;
        }
    }
}

int main() {
    int n = rand() % (MAX - 2) + 2; // Generate a random number of elements between 2 and MAX - 1
    int arr[n];

    // Fill the array with random integers
    for (int i = 0; i < n; i++) {
        arr[i] = randInt();
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    printArray(arr, n);

    // Sort the array using bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}