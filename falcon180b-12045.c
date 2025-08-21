//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} Bucket;

// Function to create a new bucket
Bucket* newBucket(int size) {
    Bucket *b = (Bucket*) malloc(sizeof(Bucket));
    b->array = (int*) malloc(size * sizeof(int));
    b->size = size;
    return b;
}

// Function to insert an element into a bucket
void insertElement(Bucket *b, int element) {
    int i = 0;
    while (i < b->size && b->array[i] < element) {
        i++;
    }
    b->array[i] = element;
}

// Function to sort an array using bucket sort
void bucketSort(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    int range = max / n;
    int mod = max % n;

    Bucket **buckets = (Bucket**) malloc(n * sizeof(Bucket*));
    for (int i = 0; i < n; i++) {
        buckets[i] = newBucket(range + (i < mod? 1 : 0));
    }

    for (int i = 0; i < n; i++) {
        insertElement(buckets[i / range], arr[i]);
    }

    int j = 0;
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < buckets[i / range]->size; k++) {
            arr[j++] = buckets[i / range]->array[k];
        }
    }

    for (int i = 0; i < n; i++) {
        free(buckets[i]->array);
        free(buckets[i]);
    }
    free(buckets);
}

int main() {
    int arr[] = { 9, 2, 8, 1, 7, 3, 5, 4, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, n);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}