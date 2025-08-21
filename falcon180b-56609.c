//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int n, i, max_val, min_val;
    int *bucket[MAX_SIZE];
    int j;

    // Initialize all buckets to NULL
    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = NULL;
    }

    // Get number of elements in the array
    printf("Enter number of elements: ");
    scanf("%d", &n);

    // Get elements of the array
    printf("Enter elements of the array: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Find the maximum and minimum values in the array
    max_val = arr[0];
    min_val = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
    }

    // Calculate the range of the array
    int range = max_val - min_val + 1;

    // Allocate memory for the buckets
    for (i = 0; i < range; i++) {
        bucket[i] = (int*) malloc(sizeof(int) * n);
    }

    // Distribute the elements into the buckets
    for (i = 0; i < n; i++) {
        j = arr[i] - min_val;
        bucket[j] = (int*) realloc(bucket[j], sizeof(int) * (n + 1));
        bucket[j][n - 1] = arr[i];
    }

    // Sort each bucket using counting sort
    for (i = 0; i < range; i++) {
        if (bucket[i]!= NULL) {
            counting_sort(bucket[i], n);
        }
    }

    // Merge the sorted buckets back into the original array
    for (i = 0; i < n; i++) {
        arr[i] = bucket[arr[i] - min_val][i];
    }

    // Print the sorted array
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

// Counting sort implementation
void counting_sort(int arr[], int n) {
    int i, j, count[MAX_SIZE];
    int output[MAX_SIZE];

    // Initialize count array to 0
    for (i = 0; i < MAX_SIZE; i++) {
        count[i] = 0;
    }

    // Count the frequency of each element
    for (i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    // Modify count array to store cumulative sum
    for (i = 1; i < MAX_SIZE; i++) {
        count[i] += count[i - 1];
    }

    // Build the output array
    for (i = n - 1; i >= 0; i--) {
        output[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }

    // Copy the output array to the original array
    for (i = 0; i < n; i++) {
        arr[i] = output[i];
    }
}