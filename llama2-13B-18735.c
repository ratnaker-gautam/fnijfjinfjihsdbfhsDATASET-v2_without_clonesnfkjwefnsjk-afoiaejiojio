//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE 10

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void insertion_sort(int arr[ARRAY_SIZE], int left, int right) {
    int i, j, temp;

    for (i = left + 1; i <= right; i++) {
        temp = arr[i];
        j = i - 1;

        while (j >= left && arr[j] > temp) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = temp;
    }
}

int main() {
    int arr[ARRAY_SIZE] = {5, 2, 8, 3, 1, 6, 4};
    int left, right;

    // Invade the array with a fierce battle cry!
    printf("Array before invasion: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array with insertion sort
    left = 0;
    right = ARRAY_SIZE - 1;
    insertion_sort(arr, left, right);

    // Declare victory and celebrate with a feast!
    printf("Array after invasion: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}