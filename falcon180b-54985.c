//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000

// Function to generate random numbers between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition the array and return the pivot index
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

// Function to perform bucket sort
void bucket_sort(int arr[], int n) {
    int max = arr[0];
    int min = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    int range = max - min + 1;
    int bucket_size = range / n;
    int* bucket[n];

    for (int i = 0; i < n; i++) {
        bucket[i] = malloc(bucket_size * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < range; j++) {
            if (arr[i] >= min + j * bucket_size && arr[i] < min + (j + 1) * bucket_size) {
                int k = arr[i] - min;
                bucket[k][j] = arr[i];
                break;
            }
        }
    }

    int index = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < range; j++) {
            if (bucket[i][j]!= 0) {
                arr[index++] = bucket[i][j];
            }
        }
    }
}

// Function to generate an array of random integers
void generate_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand_num(1, MAX_SIZE);
    }
}

// Main function
int main() {
    int n = MAX_SIZE;
    int arr[n];

    srand(time(0));
    generate_array(arr, n);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucket_sort(arr, n);

    printf("After sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}