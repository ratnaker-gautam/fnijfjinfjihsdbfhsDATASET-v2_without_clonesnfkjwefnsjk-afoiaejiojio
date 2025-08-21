//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: irregular
/*
 * This is a unique C sorting example program in an irregular style.
 * The program sorts a list of integers in ascending order using a combination of bubble sort and insertion sort.
 */

#include <stdio.h>
#include <stdlib.h>

#define LENGTH 10

void bubbleSort(int arr[], int n);
void insertionSort(int arr[], int n);

int main() {
    int arr[LENGTH] = {5, 2, 9, 7, 1, 3, 8, 6, 4, 0};
    int n = LENGTH;

    bubbleSort(arr, n);
    insertionSort(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}