//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

// Function to calculate the index of the bucket
int calculateBucketIndex(int key, int bucketSize) {
    return key * (MAX_SIZE / bucketSize);
}

// Function to sort the array using bucket sort
void bucketSort(int arr[], int n) {
    int bucketSize = MAX_SIZE / n;
    int *buckets[MAX_SIZE];

    // Create empty buckets
    for (int i = 0; i < MAX_SIZE; i++) {
        buckets[i] = NULL;
    }

    // Add elements to buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = calculateBucketIndex(arr[i], bucketSize);
        if (buckets[bucketIndex] == NULL) {
            buckets[bucketIndex] = malloc(sizeof(int));
        }
        int *bucket = buckets[bucketIndex];
        int j = 0;
        while (bucket!= NULL && j < MAX_SIZE) {
            if (bucket[j] == arr[i]) {
                break;
            }
            j++;
        }
        if (j == MAX_SIZE) {
            printf("Error: Bucket overflow\n");
            exit(0);
        }
        if (j == 0) {
            bucket[j] = arr[i];
        }
    }

    // Sort the elements in each bucket
    for (int i = 0; i < MAX_SIZE; i++) {
        if (buckets[i]!= NULL) {
            int size = 0;
            while (buckets[i][size]!= NULL) {
                size++;
            }
            for (int j = 0; j < size - 1; j++) {
                for (int k = 0; k < size - j - 1; k++) {
                    if (buckets[i][k] > buckets[i][k + 1]) {
                        int temp = buckets[i][k];
                        buckets[i][k] = buckets[i][k + 1];
                        buckets[i][k + 1] = temp;
                    }
                }
            }
        }
    }

    // Merge the sorted buckets
    int index = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (buckets[i]!= NULL) {
            int j = 0;
            while (buckets[i][j]!= NULL) {
                arr[index++] = buckets[i][j++];
            }
        }
    }
}

// Function to display the sorted array
void displayArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = { 5, 2, 9, 1, 5, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original Array:\n");
    displayArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted Array:\n");
    displayArray(arr, n);

    return 0;
}