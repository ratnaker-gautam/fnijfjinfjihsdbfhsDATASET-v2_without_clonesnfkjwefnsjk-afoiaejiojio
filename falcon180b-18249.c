//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define a struct to hold our data
typedef struct {
    int key;
    int value;
} Pair;

// Define a function to compare two pairs
int compare(void* a, void* b) {
    Pair* pairA = (Pair*) a;
    Pair* pairB = (Pair*) b;

    if (pairA->key < pairB->key) {
        return -1;
    } else if (pairA->key > pairB->key) {
        return 1;
    } else {
        return 0;
    }
}

// Define a function to perform binary search
Pair* binarySearch(Pair* arr, int size, int key) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        int cmp = compare(&arr[mid], &key);

        if (cmp == 0) {
            return &arr[mid];
        } else if (cmp < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return NULL;
}

int main() {
    // Initialize an array of pairs
    Pair arr[] = {{1, 2}, {3, 4}, {5, 6}};
    int size = sizeof(arr) / sizeof(Pair);

    // Define a key to search for
    int key = 3;

    // Perform binary search
    Pair* result = binarySearch(arr, size, key);

    if (result!= NULL) {
        printf("Found key %d with value %d\n", result->key, result->value);
    } else {
        printf("Key not found\n");
    }

    return 0;
}