//Falcon-180B DATASET v1.0 Category: Sorting ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 100

int compare(const void *a, const void *b) {
    return *(int *)a - *(int *)b;
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int arr[MAX];

    for (int i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }

    printf("Unsorted array: \n");
    printArray(arr, MAX);

    quickSort(arr, 0, MAX - 1);

    printf("Sorted array: \n");
    printArray(arr, MAX);

    return 0;
}