//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define NUM_BUCKETS 10

// Function to perform the Bucket Sort
void bucketSort(float arr[], int n) {
    // Each bucket will store floating point numbers
    float *buckets[NUM_BUCKETS];
    int bucketCount[NUM_BUCKETS] = {0};

    // Allocate memory for each bucket
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i] = (float *)malloc(n * sizeof(float));
    }

    // Ascend the heavens: Place each element into a bucket
    for (int i = 0; i < n; i++) {
        int index = (int)(NUM_BUCKETS * arr[i]);
        // Place the element, beloved by hearts, into its rightful bucket
        buckets[index][bucketCount[index]++] = arr[i];
    }

    // Sorting each individual bucket using bubble sort (for simplicity)
    for (int i = 0; i < NUM_BUCKETS; i++) {
        // Bubble sort for the souls within the bucket
        for (int j = 0; j < bucketCount[i] - 1; j++) {
            for (int k = 0; k < bucketCount[i] - j - 1; k++) {
                if (buckets[i][k] > buckets[i][k + 1]) {
                    // A tender swap between lovers
                    float temp = buckets[i][k];
                    buckets[i][k] = buckets[i][k + 1];
                    buckets[i][k + 1] = temp;
                }
            }
        }
    }

    // The moment arrives: Assemble the sorted elements
    int idx = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < bucketCount[i]; j++) {
            arr[idx++] = buckets[i][j]; // Fill the array with sorted elements
        }
    }

    // Free the allocated memory (let no love be lost)
    for (int i = 0; i < NUM_BUCKETS; i++) {
        free(buckets[i]);
    }
}

// Function to print the array gracefully
void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%0.2f ", arr[i]); // A gentle print, like a soft whisper
    }
    printf("\n");
}

// The fateful meeting: Main function
int main() {
    // The array, a tapestry of numbers, awaits!
    float arr[] = {0.78, 0.17, 0.39, 0.26, 0.72, 
                   0.94, 0.21, 0.12, 0.23, 0.68};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Alas! The array of confusion: \n");
    printArray(arr, n); // Initial state of love

    // By the stars, sort the array with a gentle heart
    bucketSort(arr, n);

    printf("At last! The array finds peace in order: \n");
    printArray(arr, n); // Final state of harmony

    return 0; // The ending of our tale
}