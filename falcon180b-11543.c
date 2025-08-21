//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 100

int arr[SIZE];

void init_array() {
    int i;
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % SIZE;
    }
}

void print_array() {
    int i;
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int binary_search(int target) {
    int left = 0;
    int right = SIZE - 1;
    int mid;

    while (left <= right) {
        mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

int main() {
    init_array();
    print_array();

    int target = rand() % SIZE;
    int result = binary_search(target);

    if (result == -1) {
        printf("Element not found\n");
    } else {
        printf("Element found at index: %d\n", result);
    }

    return 0;
}