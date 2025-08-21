//Falcon-180B DATASET v1.0 Category: Sorting ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int arr[MAX];

void generateArray() {
    int i;
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void bubbleSort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    generateArray();
    printf("Unsorted array:\n");
    printArray(arr, MAX);
    bubbleSort(arr, MAX);
    printf("Sorted array:\n");
    printArray(arr, MAX);
    return 0;
}