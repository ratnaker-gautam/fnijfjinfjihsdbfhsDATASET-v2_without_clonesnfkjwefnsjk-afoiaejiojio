//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int main() {
    int arr[SIZE];
    int search_key;
    int i;

    // Fill the array with random numbers between 1 and 100
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100 + 1;
    }

    printf("Enter the search key: ");
    scanf("%d", &search_key);

    // Call the binary search function
    int result = binary_search(arr, SIZE, search_key);

    // Print the result of the search
    if (result == -1) {
        printf("Element not found in the array.\n");
    } else {
        printf("Element found at index %d.\n", result);
    }

    return 0;
}

// Binary search function
int binary_search(int arr[], int size, int key) {
    int left = 0;
    int right = size - 1;
    int mid;

    while (left <= right) {
        mid = left + (right - left) / 2;
        if (arr[mid] == key) {
            return mid;
        } else if (arr[mid] < key) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}