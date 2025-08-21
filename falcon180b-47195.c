//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100
#define RANGE 1000

int generateRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bucketSort(int arr[], int n) {
    int i, j, min, max;
    int* buckets[MAX];

    // Create empty buckets
    for (i = 0; i < MAX; i++) {
        buckets[i] = (int*)malloc(sizeof(int) * n);
    }

    // Distribute elements into buckets
    for (i = 0; i < n; i++) {
        min = arr[i] / RANGE;
        max = min + 1;
        buckets[min][j] = arr[i];
        j++;
    }

    // Sort each bucket using insertion sort
    for (i = 0; i < MAX; i++) {
        for (j = 1; j < n; j++) {
            swap(&buckets[i][j - 1], &buckets[i][j]);
        }
    }

    // Merge sorted buckets back into original array
    i = 0;
    for (j = 0; j < MAX; j++) {
        while (buckets[j][0]!= 0) {
            arr[i] = buckets[j][0];
            i++;
            buckets[j][0] = 0;
        }
    }
}

int main() {
    int arr[MAX], n;

    // Generate random array
    srand(time(NULL));
    n = generateRandom(1, MAX);
    for (int i = 0; i < n; i++) {
        arr[i] = generateRandom(1, RANGE);
    }

    // Print unsorted array
    printf("Unsorted Array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort array using bucket sort
    bucketSort(arr, n);

    // Print sorted array
    printf("Sorted Array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}