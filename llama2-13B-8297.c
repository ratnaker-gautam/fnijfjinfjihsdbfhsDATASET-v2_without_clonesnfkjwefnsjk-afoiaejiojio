//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Function to search an element in an array
int search(int arr[], int size, int target) {
    int low = 0;
    int high = size - 1;

    // If the target is less than the first element, search from low to high
    if (arr[0] < target) {
        while (low <= high) {
            int mid = (low + high) / 2;
            if (arr[mid] == target) {
                printf("Found %d at index %d\n", target, mid + 1);
                return mid + 1;
            } else if (arr[mid] < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        printf("Not found\n");
        return -1;
    }

    // If the target is greater than the last element, search from high to low
    else {
        while (low >= high) {
            int mid = (low + high) / 2;
            if (arr[mid] == target) {
                printf("Found %d at index %d\n", target, mid + 1);
                return mid + 1;
            } else if (arr[mid] > target) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        printf("Not found\n");
        return -1;
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size = sizeof(arr) / sizeof(arr[0]);
    int target = 5;

    int result = search(arr, size, target);

    return 0;
}