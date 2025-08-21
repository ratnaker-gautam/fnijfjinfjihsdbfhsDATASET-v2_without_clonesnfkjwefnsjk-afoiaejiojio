//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100
#define SEARCH_WIDTH 10

typedef struct {
    int arr[MAX_ARRAY_SIZE];
    int size;
} array_t;

void init_array(array_t *arr) {
    int i;
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        arr->arr[i] = rand() % 100;
    }
    arr->size = MAX_ARRAY_SIZE;
}

void print_array(array_t *arr) {
    int i;
    for (i = 0; i < arr->size; i++) {
        printf("%d ", arr->arr[i]);
    }
    printf("\n");
}

int linear_search(array_t *arr, int target) {
    int i, j, mid;
    int low = 0, high = arr->size - 1;

    while (low <= high) {
        mid = (low + high) / 2;
        if (arr->arr[mid] == target) {
            return mid;
        } else if (target < arr->arr[mid]) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}

int binary_search(array_t *arr, int target) {
    int i, mid, low = 0, high = arr->size - 1;

    while (low <= high) {
        mid = (low + high) / 2;
        if (arr->arr[mid] == target) {
            return mid;
        } else if (target < arr->arr[mid]) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    array_t arr;
    init_array(&arr);
    print_array(&arr);

    int target = 42;
    int linear_result = linear_search(&arr, target);
    int binary_result = binary_search(&arr, target);

    if (linear_result != -1) {
        printf("Linear search found %d at index %d\n", target, linear_result);
    } else {
        printf("Linear search failed to find %d\n", target);
    }

    if (binary_result != -1) {
        printf("Binary search found %d at index %d\n", target, binary_result);
    } else {
        printf("Binary search failed to find %d\n", target);
    }

    return 0;
}