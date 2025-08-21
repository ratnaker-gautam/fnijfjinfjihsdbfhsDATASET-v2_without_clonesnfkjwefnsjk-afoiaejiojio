//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SEARCH_WIDTH 10
#define SEARCH_DEPTH 5

int search(int arr[], int low, int high, int target) {
    int mid = (low + high) / 2;
    int x = 0;

    if (arr[mid] == target) {
        printf("Found %d at index %d\n", target, mid);
        return mid;
    }

    if (arr[low] <= arr[high]) {
        if (arr[low] < target) {
            x = search(arr, low, (low + high) / 2, target);
        } else {
            x = search(arr, (low + high) / 2, high, target);
        }
    } else {
        if (arr[low] > target) {
            x = search(arr, (low + high) / 2, low, target);
        } else {
            x = search(arr, low, (low + high) / 2, target);
        }
    }

    return x;
}

int main() {
    int arr[SEARCH_WIDTH] = {1, 2, 3, 4, 5};
    int target = 42;
    int i = 0;

    srand(time(NULL));

    for (i = 0; i < SEARCH_WIDTH; i++) {
        arr[i] = rand() % 10;
    }

    printf("Initial array: ");
    for (i = 0; i < SEARCH_WIDTH; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int found = search(arr, 0, SEARCH_WIDTH - 1, target);

    if (found == SEARCH_WIDTH) {
        printf("Not found\n");
    } else {
        printf("Found at index %d\n", found);
    }

    return 0;
}