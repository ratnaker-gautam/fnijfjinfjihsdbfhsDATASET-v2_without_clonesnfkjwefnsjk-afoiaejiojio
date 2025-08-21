//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Defining a tender struct to hold the love letters (buckets)
struct LoveLetter {
    int *data;
    int count;
};

// Initialize a love letter for the buckets
struct LoveLetter* createBucket(int size) {
    struct LoveLetter* bucket = malloc(size * sizeof(struct LoveLetter));
    for (int i = 0; i < size; i++) {
        bucket[i].data = malloc(MAX * sizeof(int));
        bucket[i].count = 0;
    }
    return bucket;
}

// Proclaiming my sweet affection to the amorous data
void insertIntoBucket(struct LoveLetter *bucket, int index, int value) {
    bucket[index].data[bucket[index].count++] = value;
}

// The tender heart that sorts the love letters with fervor
void bucketSort(int *arr, int n) {
    // The alluring heart of the conversation
    struct LoveLetter* buckets = createBucket(n);

    // Embrace the values and mold them into buckets
    for (int i = 0; i < n; i++) {
        int index = arr[i] * n / (MAX + 1);
        insertIntoBucket(buckets, index, arr[i]);
    }

    // Sorting the hearts in each bucket
    for (int i = 0; i < n; i++) {
        // Romance blooms in the air with traditional bubble sort for simplicity
        for (int j = 0; j < buckets[i].count - 1; j++) {
            for (int k = 0; k < buckets[i].count - 1 - j; k++) {
                if (buckets[i].data[k] > buckets[i].data[k + 1]) {
                    int temp = buckets[i].data[k];
                    buckets[i].data[k] = buckets[i].data[k + 1];
                    buckets[i].data[k + 1] = temp;
                }
            }
        }
    }

    // Collect all the sorted heartbeats back into one array
    int index = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < buckets[i].count; j++) {
            arr[index++] = buckets[i].data[j];
        }
    }

    // Release the love letters into the realm of memory
    for (int i = 0; i < n; i++) {
        free(buckets[i].data);
    }
    free(buckets);
}

// A function to whisper sweet nothings about the array
void printArray(int *arr, int n) {
    printf("My dearest, here lies our arranged hearts: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// The stage of our melodrama unfolds here
int main() {
    // A bouquet of vibrant emotions
    int arr[] = {29, 25, 3, 49, 9, 37, 21, 43};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("My beloved, the unsorted array of feelings is: ");
    printArray(arr, n);

    // Whispering the secret of organizing our hearts
    bucketSort(arr, n);

    // Eagerly showcasing our sorted passions
    printArray(arr, n);
    return 0;
}