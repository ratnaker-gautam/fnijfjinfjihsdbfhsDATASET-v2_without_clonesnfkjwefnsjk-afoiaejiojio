//Falcon-180B DATASET v1.0 Category: Educational ; Style: active
#include <stdio.h>
#include <stdlib.h>

//function to swap two integers
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

//function to partition the array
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

//function to perform quick sort
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

//function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
}

int main() {
    int arr[] = { 5, 2, 8, 1, 9, 7, 3, 4, 6 };
    int size = sizeof(arr) / sizeof(arr[0]);

    //perform quick sort
    quickSort(arr, 0, size - 1);

    //print the sorted array
    printf("Sorted array: ");
    printArray(arr, size);

    return 0;
}