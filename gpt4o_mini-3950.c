//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Function to get the maximum value from the array
int getMax(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > max)
            max = arr[i];
    return max;
}

// Bucket Sort Function
void bucketSort(int arr[], int n) {
    // Step 1: Find the maximum value to determine the range of buckets
    int max = getMax(arr, n);
    
    // Step 2: Create an array of buckets. Here we use (max + 1) as we need ranges from 0 to max.
    int *buckets = (int *)calloc(max + 1, sizeof(int));
    if (!buckets) {
        printf("Memory allocation failed!\n");
        return;
    }
    
    // Step 3: Count occurrences of each value (i.e., fill the buckets)
    for (int i = 0; i < n; i++) {
        buckets[arr[i]]++; // Increment the count for this particular index or bucket
    }
    
    // Step 4: Write the sorted array back
    int index = 0;
    for (int i = 0; i <= max; i++) {
        while (buckets[i] > 0) {
            arr[index++] = i; // Place the index value into sorted array
            buckets[i]--; // Decrement the count in the bucket
        }
    }
    
    // Step 5: Free the allocated memory
    free(buckets);
}

// Function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Main function that implements the bucket sort algorithm
int main() {
    int arr[] = {4, 10, 3, 5, 1, 9, 7, 6, 2, 8};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original array:\n");
    printArray(arr, n); // Print original array

    bucketSort(arr, n); // Call the bucket sort function

    printf("Sorted array:\n");
    printArray(arr, n); // Print sorted array

    return 0;
}