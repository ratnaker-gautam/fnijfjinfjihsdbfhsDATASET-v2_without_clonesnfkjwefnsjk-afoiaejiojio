//Falcon-180B DATASET v1.0 Category: Recursive ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void swap(int arr[], int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

void quicksort(int arr[], int low, int high) {
    int pivot;
    if (low < high) {
        pivot = partition(arr, low, high);
        quicksort(arr, low, pivot - 1);
        quicksort(arr, pivot + 1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr, i, j);
        }
    }
    swap(arr, i + 1, high);
    return i + 1;
}

void printarray(int arr[], int size) {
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

    printf("Original array: ");
    printarray(arr, MAX);

    quicksort(arr, 0, MAX - 1);

    printf("Sorted array: ");
    printarray(arr, MAX);

    return 0;
}