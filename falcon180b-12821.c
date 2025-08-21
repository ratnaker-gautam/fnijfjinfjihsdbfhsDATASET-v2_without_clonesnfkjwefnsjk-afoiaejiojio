//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_VALUE 1000

// Function to generate random integers within a range
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to swap two elements in an array
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition an array using the last element as pivot
int partition(int arr[], int n) {
    int pivot = arr[n - 1];
    int i = 0;
    for (int j = 0; j < n - 1; j++) {
        if (arr[j] <= pivot) {
            swap(&arr[i], &arr[j]);
            i++;
        }
    }
    swap(&arr[i], &arr[n - 1]);
    return i;
}

// Function to perform bucket sort
void bucket_sort(int arr[], int n) {
    int max_val = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    int bucket_size = max_val / n;
    int* buckets[MAX_VALUE];
    for (int i = 0; i < MAX_VALUE; i++) {
        buckets[i] = (int*)malloc(n * sizeof(int));
    }
    for (int i = 0; i < n; i++) {
        int bucket_idx = arr[i] / bucket_size;
        int* bucket = buckets[bucket_idx];
        int j = 0;
        while (j < i && arr[j] / bucket_size == bucket_idx) {
            swap(&arr[j], &arr[i]);
            j++;
        }
        bucket[j] = arr[i];
    }
    for (int i = 0; i < n; i++) {
        arr[i] = buckets[arr[i] / bucket_size][i];
    }
    for (int i = 0; i < MAX_VALUE; i++) {
        free(buckets[i]);
    }
}

int main() {
    srand(time(NULL));
    int n = rand_int(1, MAX_SIZE);
    int arr[n];
    for (int i = 0; i < n; i++) {
        arr[i] = rand_int(1, MAX_VALUE);
    }
    printf("Unsorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    bucket_sort(arr, n);
    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}