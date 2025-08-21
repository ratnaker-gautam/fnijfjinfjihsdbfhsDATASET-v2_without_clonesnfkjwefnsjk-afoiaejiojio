//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE 100

void print_array(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int arr[], int size) {
    int i, j, done = 0;

    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                done = 0;
            } else {
                done = 1;
            }
        }
        if (!done) {
            break;
        }
    }
}

int main() {
    int arr[MAX_ARRAY_SIZE] = {0};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Generate some random numbers
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    print_array(arr, size);

    // Sort the array using bubble sort
    bubble_sort(arr, size);

    print_array(arr, size);

    return 0;
}