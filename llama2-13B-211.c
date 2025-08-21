//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Statistical analysis functions
int mean(int arr[], int size);
int median(int arr[], int size);
int mode(int arr[], int size);

// Sorting functions
void insertion_sort(int arr[], int size);
void selection_sort(int arr[], int size);
void bubble_sort(int arr[], int size);

int main() {
    int arr[ARRAY_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Statistical analysis
    printf("Before sorting:\n");
    print_array(arr, size);
    printf("Mean: %d\n", mean(arr, size));
    printf("Median: %d\n", median(arr, size));
    printf("Mode: %d\n", mode(arr, size));

    // Sorting algorithms
    insertion_sort(arr, size);
    selection_sort(arr, size);
    bubble_sort(arr, size);

    // Statistical analysis after sorting
    printf("After sorting:\n");
    print_array(arr, size);
    printf("Mean: %d\n", mean(arr, size));
    printf("Median: %d\n", median(arr, size));
    printf("Mode: %d\n", mode(arr, size));

    return 0;
}

// Print an array
void print_array(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Insertion sort
void insertion_sort(int arr[], int size) {
    int i, j, temp;

    for (i = 1; i < size; i++) {
        for (j = i - 1; j >= 0 && arr[j] > arr[i]; j--) {
            temp = arr[j];
            arr[j] = arr[i];
            arr[i] = temp;
        }
    }
}

// Selection sort
void selection_sort(int arr[], int size) {
    int i, j, min_idx, temp;

    for (i = 0; i < size - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

// Bubble sort
void bubble_sort(int arr[], int size) {
    int i, j, temp;

    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Statistical functions
int mean(int arr[], int size) {
    int sum = 0;
    int i;

    for (i = 0; i < size; i++) {
        sum += arr[i];
    }

    return sum / size;
}

int median(int arr[], int size) {
    int mid = size / 2;
    int left = 0, right = size - 1;

    if (size % 2 == 0) {
        return (arr[mid] + arr[mid + 1]) / 2;
    } else {
        return arr[mid];
    }
}

int mode(int arr[], int size) {
    int freq[10] = {0};
    int i;

    for (i = 0; i < size; i++) {
        freq[arr[i] - '0']++;
    }

    int mode = -1;
    int max_freq = freq[0];

    for (i = 1; i < 10; i++) {
        if (freq[i] > max_freq) {
            max_freq = freq[i];
            mode = i;
        }
    }

    return mode;
}