//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Function to swap two elements
void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// Function to create an array with random integers
void createArray(int arr[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    int range = max / n;
    int* bucket[MAX];

    for (int i = 0; i < n; i++) {
        int index = arr[i] / range;
        if (bucket[index] == NULL) {
            bucket[index] = (int*) malloc(sizeof(int) * (n / max));
        }
        int* temp = (int*) realloc(bucket[index], sizeof(int) * (n / max));
        bucket[index] = temp;
        int* pos = &bucket[index][0];
        while (*pos!= 0) {
            pos++;
        }
        *pos = arr[i];
    }

    int j = 0;
    for (int i = 0; i < n; i++) {
        if (bucket[i]!= NULL) {
            for (int k = 0; k < *(int*) bucket[i]; k++) {
                arr[j++] = *(int*) bucket[i];
            }
        }
    }
}

// Main function
int main() {
    int n = 10;
    int arr[MAX];

    createArray(arr, n);
    printf("Original array:\n");
    printArray(arr, n);

    bucketSort(arr, n);
    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}