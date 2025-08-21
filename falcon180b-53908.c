//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>

/* Define the maximum size of the array */
#define MAX_SIZE 100

/* Function to perform binary search on the array */
int binary_search(int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;

    /* Loop until the target is found or the search range is empty */
    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1; /* Target not found */
}

int main() {
    int arr[MAX_SIZE];
    int size, target;

    /* Initialize the array with random numbers */
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    /* Get the size of the array from the user */
    printf("Enter the size of the array: ");
    scanf("%d", &size);

    /* Get the target value from the user */
    printf("Enter the target value: ");
    scanf("%d", &target);

    /* Perform binary search and print the result */
    int result = binary_search(arr, size, target);

    if (result == -1) {
        printf("Target not found in the array.\n");
    } else {
        printf("Target found at index %d.\n", result);
    }

    return 0;
}