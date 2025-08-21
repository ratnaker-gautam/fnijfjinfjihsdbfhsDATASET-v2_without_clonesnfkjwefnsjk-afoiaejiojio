//Code Llama-13B DATASET v1.0 Category: Bucket Sort Implementation ; Style: expert-level
// Bucket sort implementation in C
#include <stdio.h>
#include <stdlib.h>

// Function to sort the given array using bucket sort
void bucketSort(int arr[], int n)
{
    // Initialize the buckets
    int *buckets[n];

    // Initialize the max and min values in the array
    int min = arr[0];
    int max = arr[0];

    // Loop through the array and find the max and min values
    for (int i = 1; i < n; i++)
    {
        if (arr[i] < min)
        {
            min = arr[i];
        }
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    // Calculate the number of buckets needed
    int numBuckets = max - min + 1;

    // Initialize the buckets with the min and max values
    for (int i = 0; i < numBuckets; i++)
    {
        buckets[i] = (int *)malloc(sizeof(int) * n);
        buckets[i][0] = min + i;
        buckets[i][n - 1] = min + i;
    }

    // Loop through the array and add the values to the appropriate buckets
    for (int i = 0; i < n; i++)
    {
        int index = arr[i] - min;
        buckets[index][index] = arr[i];
    }

    // Sort the buckets using insertion sort
    for (int i = 0; i < numBuckets; i++)
    {
        insertionSort(buckets[i], n);
    }

    // Combine the sorted buckets
    int sortedIndex = 0;
    for (int i = 0; i < numBuckets; i++)
    {
        for (int j = 0; j < n; j++)
        {
            arr[sortedIndex++] = buckets[i][j];
        }
    }

    // Free the buckets
    for (int i = 0; i < numBuckets; i++)
    {
        free(buckets[i]);
    }
}

// Function to sort the given array using insertion sort
void insertionSort(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main()
{
    int arr[] = {4, 2, 7, 1, 3, 9, 6, 8, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    // Sort the array using bucket sort
    bucketSort(arr, n);

    // Print the sorted array
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}