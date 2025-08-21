//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 100
#define MAX_VALUE 1000

// Function to generate random numbers
int rand_num() {
    return rand() % MAX_VALUE;
}

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition the array
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Function to perform the bucket sort
void bucket_sort(int arr[], int n) {
    int buckets[MAX_SIZE];
    memset(buckets, 0, sizeof(buckets));

    // Fill the buckets
    for (int i = 0; i < n; i++) {
        int bucket_index = arr[i] / (MAX_VALUE / MAX_SIZE);
        buckets[bucket_index]++;
    }

    // Sort each bucket
    int index = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (buckets[i] > 0) {
            int j = 0;
            while (buckets[i] > 0) {
                arr[index++] = i * (MAX_VALUE / MAX_SIZE);
                buckets[i]--;
            }
        }
    }
}

// Function to print the sorted array
void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int n = rand() % 20 + 5;
    int arr[n];

    // Fill the array with random numbers
    for (int i = 0; i < n; i++) {
        arr[i] = rand_num();
    }

    // Print the unsorted array
    printf("Unsorted array:\n");
    print_array(arr, n);

    // Perform the bucket sort
    bucket_sort(arr, n);

    // Print the sorted array
    printf("Sorted array:\n");
    print_array(arr, n);

    return 0;
}