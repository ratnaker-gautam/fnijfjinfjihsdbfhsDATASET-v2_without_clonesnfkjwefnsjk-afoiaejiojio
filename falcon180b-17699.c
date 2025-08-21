//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int arr[MAX_SIZE];
    int n, search_val;
    clock_t start_time, end_time;
    double elapsed_time;

    // Generate random array
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100000;
    }

    // Get search value from user
    printf("Enter the value to search: ");
    scanf("%d", &search_val);

    // Perform binary search
    start_time = clock();
    int result = binary_search(arr, search_val, 0, MAX_SIZE - 1);
    end_time = clock();
    elapsed_time = (double) (end_time - start_time) / CLOCKS_PER_SEC;

    // Print result
    if (result == -1) {
        printf("Value not found in array.\n");
    } else {
        printf("Value found at index %d.\n", result);
    }

    // Print time taken
    printf("Time taken for search: %.4f seconds.\n", elapsed_time);

    return 0;
}

// Recursive binary search function
int binary_search(int arr[], int search_val, int left, int right) {
    if (left > right) {
        return -1; // Value not found
    }

    int mid = left + (right - left) / 2;

    if (arr[mid] == search_val) {
        return mid; // Value found
    } else if (arr[mid] > search_val) {
        return binary_search(arr, search_val, left, mid - 1);
    } else {
        return binary_search(arr, search_val, mid + 1, right);
    }
}