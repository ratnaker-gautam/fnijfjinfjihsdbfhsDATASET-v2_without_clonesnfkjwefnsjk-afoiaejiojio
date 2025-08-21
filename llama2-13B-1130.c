//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void bubbleSort(int arr[ARRAY_SIZE]) {
    int i, j, temp;

    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        for (j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binarySearch(int arr[ARRAY_SIZE], int target) {
    int low = 0, high = ARRAY_SIZE - 1;

    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

int main() {
    int arr[ARRAY_SIZE] = {4, 2, 7, 1, 3, 6, 5, 8, 9, 10};
    int target = 8;

    clock_t start = clock();

    // Sort the array using bubble sort
    bubbleSort(arr);

    // Search the array for the target element using binary search
    int index = binarySearch(arr, target);

    clock_t end = clock();

    printf("Sorting took: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    if (index != -1) {
        printf("Target element found at index %d\n", index);
    } else {
        printf("Target element not found\n");
    }

    return 0;
}