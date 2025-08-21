//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

// Function to sort an array of integers
void sortInts(int arr[], int low, int high) {
    int i, j, temp;

    // Base case: If the length of the array is 1 or less, return
    if (low >= high) return;

    // Partition the array into two halves
    int mid = (low + high) / 2;
    for (i = low; i < high; i++) {
        if (arr[i] < arr[mid]) {
            // Swap elements before and after the partition point
            temp = arr[i];
            arr[i] = arr[mid];
            arr[mid] = temp;
        }
    }

    // Recursively sort the two halves
    sortInts(arr, low, mid - 1);
    sortInts(arr, mid + 1, high);
}

// Function to sort an array of strings
void sortStrings(char arr[], int low, int high) {
    int i, j, temp;

    // Base case: If the length of the array is 1 or less, return
    if (low >= high) return;

    // Partition the array into two halves
    int mid = (low + high) / 2;
    for (i = low; i < high; i++) {
        if (strcmp(arr[i], arr[mid]) < 0) {
            // Swap elements before and after the partition point
            temp = strdup(arr[i]);
            arr[i] = strdup(arr[mid]);
            arr[mid] = temp;
        }
    }

    // Recursively sort the two halves
    sortStrings(arr, low, mid - 1);
    sortStrings(arr, mid + 1, high);
}

int main() {
    int nums[MAX_LENGTH] = {4, 2, 7, 1, 3};
    char strs[MAX_LENGTH][20] = {"apple", "banana", "cherry", "dino", "elephant"};
    int i, j;

    // Sort the integer array
    sortInts(nums, 0, sizeof(nums) / sizeof(nums[0]) - 1);
    printf("Sorted integers: \n");
    for (i = 0; i < sizeof(nums) / sizeof(nums[0]); i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    // Sort the string array
    sortStrings(strs, 0, sizeof(strs) / sizeof(strs[0]) - 1);
    printf("Sorted strings: \n");
    for (i = 0; i < sizeof(strs) / sizeof(strs[0]); i++) {
        printf("%s ", strs[i]);
    }
    printf("\n");

    return 0;
}