//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100000
#define RANGE 1000000

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void generateArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % RANGE;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucketSort(int arr[], int size) {
    int *bucket[MAX];
    for (int i = 0; i < MAX; i++) {
        bucket[i] = NULL;
    }

    for (int i = 0; i < size; i++) {
        int index = arr[i] / RANGE;
        if (bucket[index] == NULL) {
            bucket[index] = malloc(sizeof(int));
        }
        int *temp = realloc(bucket[index], sizeof(int) * (i + 2));
        if (temp!= NULL) {
            bucket[index] = temp;
        }
        bucket[index][i] = arr[i];
    }

    for (int i = 0; i < MAX; i++) {
        quickSort(bucket[i], 0, size - 1);
    }

    int k = 0;
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < size; j++) {
            arr[k++] = bucket[i][j];
        }
    }
}

int main() {
    int size = 10;
    int arr[size];

    generateArray(arr, size);
    printf("Unsorted array: ");
    printArray(arr, size);

    bucketSort(arr, size);
    printf("Sorted array: ");
    printArray(arr, size);

    return 0;
}