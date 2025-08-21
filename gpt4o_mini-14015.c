//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// A noble tale where hearts are thrown into buckets
struct Bucket {
    int *arr;
    int count;
};

// Function to create buckets worthy of love
struct Bucket* createBuckets(int num_buckets) {
    struct Bucket *buckets = (struct Bucket *)malloc(num_buckets * sizeof(struct Bucket));
    for (int i = 0; i < num_buckets; i++) {
        buckets[i].arr = (int *)malloc(MAX * sizeof(int));
        buckets[i].count = 0;
    }
    return buckets;
}

// A function of great profundity, a gift to cast rocks
void bucketSort(int *arr, int n) {
    int max_value = arr[0];
    // Find the maximum value to determine the range of buckets
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_value) {
            max_value = arr[i];
        }
    }

    int num_buckets = max_value / 10 + 1;
    struct Bucket *buckets = createBuckets(num_buckets);

    // Cast our numbers into the arms of their respective buckets
    for (int i = 0; i < n; i++) {
        int index = arr[i] / 10;
        buckets[index].arr[buckets[index].count++] = arr[i];
    }

    // For each bucket, we sort within the range of passions
    for (int i = 0; i < num_buckets; i++) {
        if (buckets[i].count > 0) {
            // Here we apply a simple insertion sort for unsorted hearts
            for (int j = 1; j < buckets[i].count; j++) {
                int current = buckets[i].arr[j];
                int k = j - 1;
                while (k >= 0 && buckets[i].arr[k] > current) {
                    buckets[i].arr[k + 1] = buckets[i].arr[k];
                    k--;
                }
                buckets[i].arr[k + 1] = current;
            }
        }
    }

    // We gather the sorted hearts back into a single array
    int index = 0;
    for (int i = 0; i < num_buckets; i++) {
        if (buckets[i].count > 0) {
            for (int j = 0; j < buckets[i].count; j++) {
                arr[index++] = buckets[i].arr[j];
            }
        }
    }

    // Deleting the signs of our romances once they are sorted
    for (int i = 0; i < num_buckets; i++) {
        free(buckets[i].arr);
    }
    free(buckets);
}

// A sonnet of numbers for display
void printArray(int *arr, int size) {
    printf("Lo! The hearts now sorted in the array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Act of the main play where heroes arise
int main() {
    int arr[] = {85, 35, 75, 10, 45, 25, 55, 90, 5, 30};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Alas! The unsorted hearts:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printArray(arr, n);

    return 0;
}