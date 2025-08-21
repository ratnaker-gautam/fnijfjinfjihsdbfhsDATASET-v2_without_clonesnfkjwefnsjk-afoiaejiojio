//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VALUE 100
#define BUCKET_COUNT 10

// A whimsical function to illustrate how buckets transport our float friends:
typedef struct Bucket {
    float *items;
    int itemCount;
} Bucket;

// Function to create buckets with a specific capacity
Bucket* createBuckets(int count) {
    Bucket* buckets = (Bucket*)malloc(count * sizeof(Bucket));
    if (!buckets) {
        fprintf(stderr, "Memory allocation for buckets failed!\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < count; i++) {
        buckets[i].items = (float*)malloc(MAX_VALUE * sizeof(float));
        buckets[i].itemCount = 0;
    }
    return buckets;
}

// Function to free the memory allocated for buckets
void freeBuckets(Bucket* buckets, int count) {
    for (int i = 0; i < count; i++) {
        free(buckets[i].items);
    }
    free(buckets);
}

// A playful function that gathers numbers into their rightful bucket:
void bucketSort(float arr[], int n) {
    Bucket* buckets = createBuckets(BUCKET_COUNT);
    
    for (int i = 0; i < n; i++) {
        int index = (int)(arr[i] * BUCKET_COUNT); // bucket index calculation
        if (index >= BUCKET_COUNT) {
            index = BUCKET_COUNT - 1;
        }
        buckets[index].items[buckets[index].itemCount++] = arr[i]; // Stash it away!
    }
    
    // Now, unleash the joy of sorting inside each bucket:
    for (int i = 0; i < BUCKET_COUNT; i++) {
        if (buckets[i].itemCount > 0) {
            for (int j = 0; j < buckets[i].itemCount - 1; j++) {
                for (int k = 0; k < buckets[i].itemCount - j - 1; k++) {
                    if (buckets[i].items[k] > buckets[i].items[k + 1]) {
                        float temp = buckets[i].items[k];
                        buckets[i].items[k] = buckets[i].items[k + 1]; // Bubble it up!
                        buckets[i].items[k + 1] = temp;
                    }
                }
            }
        }
    }
    
    // Collect all the sorted buckets together:
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        for (int j = 0; j < buckets[i].itemCount; j++) {
            arr[index++] = buckets[i].items[j];
        }
    }
    
    freeBuckets(buckets, BUCKET_COUNT);
}

// A fanciful function that initiates the bucket sorting odyssey:
void printArray(float arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

int main() {
    // Our cast of numbers, frolicking through time:
    float arr[] = {0.54, 0.23, 0.78, 0.12, 0.89, 0.45, 0.67, 0.11, 0.32, 0.95};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Before sorting: \n");
    printArray(arr, n);
    
    bucketSort(arr, n);
    
    printf("After sorting: \n");
    printArray(arr, n);
    
    return 0;
}