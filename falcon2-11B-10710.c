//Falcon2-11B DATASET v1.0 Category: Searching algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to search for a given element in an array
int searchElement(int array[], int n, int element) {
    int i;
    for (i = 0; i < n; i++) {
        if (array[i] == element) {
            return i;
        }
    }
    return -1; // Element not found
}

// Function to perform binary search on an array
int binarySearch(int array[], int left, int right, int element) {
    if (left > right) {
        return -1; // Element not found
    }
    int mid = (left + right) / 2;
    if (array[mid] == element) {
        return mid;
    } else if (array[mid] > element) {
        return binarySearch(array, left, mid - 1, element);
    } else {
        return binarySearch(array, mid + 1, right, element);
    }
}

int main() {
    int array[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    int n = sizeof(array) / sizeof(array[0]);
    int element = 5;

    printf("Array elements: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    int index = searchElement(array, n, element);
    if (index!= -1) {
        printf("Element found at index %d\n", index);
    } else {
        printf("Element not found\n");
    }

    int result = binarySearch(array, 0, n - 1, element);
    if (result!= -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}