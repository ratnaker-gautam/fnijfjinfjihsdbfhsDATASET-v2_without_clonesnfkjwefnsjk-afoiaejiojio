//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {
    int arr[MAX_SIZE], n, search_key;
    srand(time(NULL));

    // Generating random array
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    // Sorting the array in descending order
    for (int i = 0; i < MAX_SIZE - 1; i++) {
        for (int j = i + 1; j < MAX_SIZE; j++) {
            if (arr[i] < arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Taking user input for search key
    printf("Enter the search key: ");
    scanf("%d", &search_key);

    // Performing search operation
    int result = binary_search(arr, search_key, 0, MAX_SIZE - 1);

    // Displaying the result
    if (result == -1) {
        printf("Element not found in the array.\n");
    } else {
        printf("Element found at index %d.\n", result);
    }

    return 0;
}

// Binary search function
int binary_search(int arr[], int key, int low, int high) {
    if (high >= low) {
        int mid = low + (high - low) / 2;

        // If key is found at mid
        if (arr[mid] == key) {
            return mid;
        }

        // If key is greater than mid
        if (arr[mid] < key) {
            return binary_search(arr, key, mid + 1, high);
        }

        // If key is smaller than mid
        return binary_search(arr, key, low, mid - 1);
    }

    // Key not found in the array
    return -1;
}