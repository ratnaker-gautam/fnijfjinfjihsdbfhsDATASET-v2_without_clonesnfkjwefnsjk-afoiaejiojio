//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>

// Structure for representing a bucket
typedef struct Bucket {
    int *arr;
    int size;
} Bucket;

// Function to create a bucket
Bucket createBucket(int capacity) {
    Bucket bucket;
    bucket.arr = (int*)malloc(capacity * sizeof(int));
    bucket.size = 0;
    return bucket;
}

// Function to handle the distribution of knights (numbers) into buckets
void bucketSort(int *array, int n) {
    // Step 1: Create an array of buckets
    int maxValue = array[0];
    int minValue = array[0];
    for (int i = 1; i < n; i++) {
        if (array[i] > maxValue) {
            maxValue = array[i];
        }
        if (array[i] < minValue) {
            minValue = array[i];
        }
    }
    
    int bucketCount = (maxValue - minValue) / n + 1;
    Bucket *buckets = (Bucket*)malloc(bucketCount * sizeof(Bucket));

    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = createBucket(n);
    }

    // Step 2: Distribute knights to corresponding buckets
    for (int i = 0; i < n; i++) {
        int index = (array[i] - minValue) / n;
        buckets[index].arr[buckets[index].size++] = array[i];
    }

    // Step 3: Sort each bucket and merge
    int index = 0;
    for (int i = 0; i < bucketCount; i++) {
        if (buckets[i].size > 0) {
            // Simple insertion sort for each bucket
            for (int j = 1; j < buckets[i].size; j++) {
                int key = buckets[i].arr[j];
                int k = j - 1;
                while (k >= 0 && buckets[i].arr[k] > key) {
                    buckets[i].arr[k + 1] = buckets[i].arr[k];
                    k--;
                }
                buckets[i].arr[k + 1] = key;
            }
            // Gather sorted bucket back to the main array
            for (int j = 0; j < buckets[i].size; j++) {
                array[index++] = buckets[i].arr[j];
            }
        }
        free(buckets[i].arr);
    }
    free(buckets);
}

// Function to print the knights' numbers in order
void displayKnights(int *array, int size) {
    printf("The Brave Knights have arranged themselves in order: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Entry point of the program
int main() {
    // Brave knights (numbers) that we wish to sort
    int knights[] = {34, 7, 23, 32, 5, 62, 32, 10, 90, 42};
    int size = sizeof(knights) / sizeof(knights[0]);

    // Display initial order of the knights
    printf("Initial order of Knights:\n");
    displayKnights(knights, size);

    // Sort the knights using the brave bucket sort
    bucketSort(knights, size);

    // Display the final ordered knights
    displayKnights(knights, size);

    return 0;
}