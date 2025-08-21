//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>

// Function to sort an array using bucket sort
void bucketSort(int arr[], int n)
{
    // Create n empty buckets
    int i, j;
    int buckets[n];
    for (i = 0; i < n; i++) {
        buckets[i] = 0;
    }

    // Insert elements into their respective buckets
    for (i = 0; i < n; i++) {
        int bucketIndex = arr[i] / n;
        buckets[bucketIndex]++;
    }

    // Sort the elements in each bucket
    for (i = 0; i < n; i++) {
        while (buckets[i] > 0) {
            int index = i * n + buckets[i] - 1;
            arr[index] = i;
            buckets[i]--;
        }
    }
}

// Function to print an array
void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Driver code
int main()
{
    int arr[] = { 5, 3, 1, 7, 4, 1, 2, 8, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Sort the array using bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    printArray(arr, n);

    return 0;
}