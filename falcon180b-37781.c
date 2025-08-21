//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: minimalist
#include <stdio.h>

// function to search for an element in an array using binary search
int binarySearch(int arr[], int size, int val) {
    // initialize the indices
    int left = 0;
    int right = size - 1;

    // loop until the search range is empty
    while (left <= right) {
        // calculate the middle index
        int mid = (left + right) / 2;

        // if the middle element is the target, return its index
        if (arr[mid] == val) {
            return mid;
        }

        // if the middle element is less than the target, search the right half
        else if (arr[mid] < val) {
            left = mid + 1;
        }

        // if the middle element is greater than the target, search the left half
        else {
            right = mid - 1;
        }
    }

    // if the target is not found, return -1
    return -1;
}

// function to display the contents of an array
void displayArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// main function
int main() {
    // initialize an array of integers
    int arr[] = { 1, 3, 5, 7, 9, 11, 13, 15, 17, 19 };
    int size = sizeof(arr) / sizeof(arr[0]);

    // display the contents of the array
    printf("Array:\n");
    displayArray(arr, size);

    // search for an element in the array using binary search
    int target = 7;
    int index = binarySearch(arr, size, target);

    // if the element is found, display its index
    if (index!= -1) {
        printf("Element %d found at index %d\n", target, index);
    }

    // if the element is not found, display a message
    else {
        printf("Element %d not found in the array\n", target);
    }

    return 0;
}