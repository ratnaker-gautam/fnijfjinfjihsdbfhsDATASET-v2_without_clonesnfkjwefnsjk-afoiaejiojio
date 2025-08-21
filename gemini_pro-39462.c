//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to print an array
void printArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to sort an array using bubble sort
void bubbleSort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Function to sort an array using selection sort
void selectionSort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min]) {
                min = j;
            }
        }
        swap(&arr[i], &arr[min]);
    }
}

// Function to sort an array using insertion sort
void insertionSort(int *arr, int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && key < arr[j]) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to sort an array using merge sort
void mergeSort(int *arr, int size) {
    if (size <= 1) {
        return;
    }

    int mid = size / 2;
    int *left = malloc(mid * sizeof(int));
    int *right = malloc((size - mid) * sizeof(int));

    for (int i = 0; i < mid; i++) {
        left[i] = arr[i];
    }
    for (int i = mid; i < size; i++) {
        right[i - mid] = arr[i];
    }

    mergeSort(left, mid);
    mergeSort(right, size - mid);

    int i = 0;
    int j = 0;
    int k = 0;

    while (i < mid && j < size - mid) {
        if (left[i] < right[j]) {
            arr[k] = left[i];
            i++;
        } else {
            arr[k] = right[j];
            j++;
        }
        k++;
    }

    while (i < mid) {
        arr[k] = left[i];
        i++;
        k++;
    }

    while (j < size - mid) {
        arr[k] = right[j];
        j++;
        k++;
    }

    free(left);
    free(right);
}

// Function to sort an array using quick sort
void quickSort(int *arr, int size) {
    if (size <= 1) {
        return;
    }

    int pivot = arr[size / 2];
    int i = 0;
    int j = size - 1;

    while (i <= j) {
        while (arr[i] < pivot) {
            i++;
        }
        while (arr[j] > pivot) {
            j--;
        }
        if (i <= j) {
            swap(&arr[i], &arr[j]);
            i++;
            j--;
        }
    }

    if (j > 0) {
        quickSort(arr, j + 1);
    }
    if (i < size) {
        quickSort(&arr[i], size - i);
    }
}

int main() {
    int arr[] = { 64, 34, 25, 12, 22, 11, 90 };
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Unsorted array:\n");
    printArray(arr, size);

    printf("Bubble sorted array:\n");
    bubbleSort(arr, size);
    printArray(arr, size);

    printf("Selection sorted array:\n");
    selectionSort(arr, size);
    printArray(arr, size);

    printf("Insertion sorted array:\n");
    insertionSort(arr, size);
    printArray(arr, size);

    printf("Merge sorted array:\n");
    mergeSort(arr, size);
    printArray(arr, size);

    printf("Quick sorted array:\n");
    quickSort(arr, size);
    printArray(arr, size);

    return 0;
}