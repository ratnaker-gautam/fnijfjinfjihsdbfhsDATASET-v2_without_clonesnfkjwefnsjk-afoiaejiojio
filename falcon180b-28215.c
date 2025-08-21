//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define RANGE 1000000

// Function to generate random integers
int generateRandomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to perform bucket sort on an array
void bucketSort(int arr[], int n) {
    int i, j, k, index;
    int buckets[RANGE];

    // Initialize all buckets to empty
    for (i = 0; i < RANGE; i++)
        buckets[i] = -1;

    // Insert each element into its respective bucket
    for (i = 0; i < n; i++) {
        index = arr[i] / RANGE;
        if (buckets[index] == -1)
            buckets[index] = i;
        else {
            j = buckets[index];
            while (j!= -1) {
                j = (j + 1) % n;
            }
            buckets[index] = j;
        }
    }

    // Sort each bucket using insertion sort
    for (i = 0; i < RANGE; i++) {
        if (buckets[i]!= -1) {
            for (j = buckets[i]; j!= -1; j = (j + 1) % n) {
                k = j;
                while (k > 0 && arr[k - 1] > arr[k]) {
                    swap(&arr[k - 1], &arr[k]);
                    k--;
                }
            }
        }
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Main function
int main() {
    int i, n;
    int arr[MAX_SIZE];

    // Generate random integers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++)
        arr[i] = generateRandomInt(0, RANGE);

    // Sort the array using bucket sort
    n = sizeof(arr) / sizeof(arr[0]);
    bucketSort(arr, n);

    // Print the sorted array
    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}