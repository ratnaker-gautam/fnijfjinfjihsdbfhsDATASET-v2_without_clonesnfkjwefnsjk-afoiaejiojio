//Falcon-180B DATASET v1.0 Category: Sorting ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubble_sort(int arr[], int size) {
    int swapped;
    for (int i = 0; i < size - 1; i++) {
        swapped = 0;
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void selection_sort(int arr[], int size) {
    int min_idx;
    for (int i = 0; i < size - 1; i++) {
        min_idx = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        swap(&arr[i], &arr[min_idx]);
    }
}

void insertion_sort(int arr[], int size) {
    int key, j;
    for (int i = 1; i < size; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void merge_sort(int arr[], int size) {
    if (size <= 1) {
        return;
    }
    int mid = size / 2;
    int *left = malloc(mid * sizeof(int));
    int *right = malloc((size - mid) * sizeof(int));
    int left_size = 0, right_size = 0;
    for (int i = 0; i < mid; i++) {
        left[left_size++] = arr[i];
    }
    for (int i = mid; i < size; i++) {
        right[right_size++] = arr[i];
    }
    merge_sort(left, mid);
    merge_sort(right, size - mid);
    int left_idx = 0, right_idx = 0, merged_idx = 0;
    while (left_idx < mid && right_idx < size - mid) {
        if (left[left_idx] <= right[right_idx]) {
            arr[merged_idx++] = left[left_idx++];
        } else {
            arr[merged_idx++] = right[right_idx++];
        }
    }
    while (left_idx < mid) {
        arr[merged_idx++] = left[left_idx++];
    }
    while (right_idx < size - mid) {
        arr[merged_idx++] = right[right_idx++];
    }
    free(left);
    free(right);
}

int main() {
    srand(time(NULL));
    int arr[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }
    print_array(arr, MAX_SIZE);
    bubble_sort(arr, MAX_SIZE);
    print_array(arr, MAX_SIZE);
    selection_sort(arr, MAX_SIZE);
    print_array(arr, MAX_SIZE);
    insertion_sort(arr, MAX_SIZE);
    print_array(arr, MAX_SIZE);
    merge_sort(arr, MAX_SIZE);
    print_array(arr, MAX_SIZE);
    return 0;
}