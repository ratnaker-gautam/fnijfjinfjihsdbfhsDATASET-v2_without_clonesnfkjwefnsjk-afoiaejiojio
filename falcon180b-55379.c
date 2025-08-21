//Falcon-180B DATASET v1.0 Category: Sorting ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {
    int arr[MAX_SIZE];
    int i, n;

    // Fill the array with random numbers between 1 and 1000
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 1000 + 1;
    }

    // Ask the user for the size of the array
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    if (n > MAX_SIZE) {
        printf("Error: Array size too large.\n");
        return 1;
    }

    // Create a copy of the original array
    int* sorted_arr = (int*)malloc(n * sizeof(int));
    if (sorted_arr == NULL) {
        printf("Error: Memory allocation failed.\n");
        return 1;
    }

    // Copy the elements of the original array to the sorted array
    for (i = 0; i < n; i++) {
        sorted_arr[i] = arr[i];
    }

    // Sort the array using merge sort
    merge_sort(sorted_arr, 0, n - 1);

    // Print the sorted array
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", sorted_arr[i]);
    }
    printf("\n");

    // Free the memory allocated for the sorted array
    free(sorted_arr);

    return 0;
}

// Merge sort function
void merge_sort(int arr[], int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    merge_sort(arr, left, mid);
    merge_sort(arr, mid + 1, right);

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            arr[k++] = arr[i++];
        } else {
            arr[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        arr[k++] = arr[i++];
    }
}