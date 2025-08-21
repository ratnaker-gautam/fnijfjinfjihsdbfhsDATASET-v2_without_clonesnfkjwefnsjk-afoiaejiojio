//Falcon2-11B DATASET v1.0 Category: Searching algorithm ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize random seed
    srand(time(0));

    // Define input array
    int arr[] = {5, 10, 15, 20, 25, 30, 35, 40, 45, 50};
    int size = sizeof(arr) / sizeof(arr[0]);

    // Define target value
    int target = rand() % size + 1;

    // Define search function
    int search(int arr[], int size, int target) {
        // Loop through array until target is found or array is exhausted
        for (int i = 0; i < size; i++) {
            // If current element is the target, return index of element
            if (arr[i] == target) {
                return i;
            }
        }

        // If target is not found, return -1
        return -1;
    }

    // Define helper function to print array
    void print_array(int arr[], int size) {
        // Loop through array and print each element
        for (int i = 0; i < size; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    }

    // Print array
    printf("Original array: ");
    print_array(arr, size);

    // Call search function and print result
    int index = search(arr, size, target);
    if (index == -1) {
        printf("Target not found\n");
    } else {
        printf("Target found at index %d\n", index);
    }

    // Print array with target removed
    int temp = arr[index];
    for (int i = 0; i < size; i++) {
        if (i!= index) {
            arr[i] = arr[i + 1];
        }
    }
    arr[size - 1] = temp;
    printf("Array after removing target: ");
    print_array(arr, size);

    return 0;
}