//Falcon2-11B DATASET v1.0 Category: Game ; Style: high level of detail
#include <stdio.h>
#include <string.h>

// Function to find the minimum number in a given array
int findMin(int arr[], int n) {
    int min = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    return min;
}

// Function to sort the array in ascending order using bubble sort
void sortArray(int arr[], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Function to print an array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {64, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    printArray(arr, n);

    int min = findMin(arr, n);
    printf("Minimum element: %d\n", min);

    sortArray(arr, n);
    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}