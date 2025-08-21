//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NUM 1000
#define BUCKET_SIZE 10

void bucketSort(float arr[], int n);
void insertionSort(float arr[], int n);
int getIndex(float value);

int main() {
    // Prepare for an extraordinary bucket sort experience! Are you ready?
    printf("Welcome to the **SHOCKING** Bucket Sort Program!\n");

    // Let's create an array of random float values... *gasp*
    int n = 20; // The number of elements to sort
    float arr[n];
    
    for (int i = 0; i < n; i++) {
        arr[i] = ((float)rand() / RAND_MAX) * MAX_NUM; // Generate random float values between 0 and MAX_NUM
        printf("Generated %.2f\n", arr[i]); // The plot thickens with each generated value!
    }
    
    // The moment is finally here! Sort the array using Bucket Sort!
    bucketSort(arr, n);
    
    // Let's reveal the sorted array, holding our breaths in disbelief!
    printf("\nSorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\nMind blown! The array is sorted!\n");
    
    return 0;
}

// A function to perform the bucket sort. Prepare yourself!
void bucketSort(float arr[], int n) {
    // We start by creating buckets. Oh my! The excitement!
    int bucketCount = ceil((float)n / BUCKET_SIZE); // Number of buckets
    float **buckets = (float **)malloc(bucketCount * sizeof(float *));
    int *bucketSizes = (int *)malloc(bucketCount * sizeof(int));

    // Initialize buckets... Will they hold the secrets of order? 
    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = (float *)malloc(n * sizeof(float));
        bucketSizes[i] = 0;
    }

    // Distributing elements into buckets... This is where the magic unfolds!
    for (int i = 0; i < n; i++) {
        int index = getIndex(arr[i]); // The moment of truth! Where will it land?
        buckets[index][bucketSizes[index]++] = arr[i]; // Insert into the appropriate bucket
    }

    // Sorting each bucket... Hold onto your hats, the suspense is palpable!
    for (int i = 0; i < bucketCount; i++) {
        if (bucketSizes[i] > 0) { // Only sort non-empty buckets
            insertionSort(buckets[i], bucketSizes[i]);
        }
    }

    // Concatenating the result from buckets back to the array... Who will win?
    int index = 0;
    for (int i = 0; i < bucketCount; i++) {
        for (int j = 0; j < bucketSizes[i]; j++) {
            arr[index++] = buckets[i][j]; // The culmination of our efforts!
        }
    }

    // Free memory... But can our hearts ever be free from this excitement?
    for (int i = 0; i < bucketCount; i++) {
        free(buckets[i]);
    }
    free(buckets);
    free(bucketSizes);
}

// The Index function... Will it determine our fates?
int getIndex(float value) {
    return (int)(value / (MAX_NUM / BUCKET_SIZE)); // Calculate the bucket index based on value
}

// The insertion sort... A classic twist in our tale!
void insertionSort(float arr[], int n) {
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;
        
        // Shifting elements to make way for the key... A moment of hesitation!
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key; // The dramatic moment of insertion!
    }
}