//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

void bucketSort(int *arr, int n)
{
    int i, j;
    int max = arr[0];
    int min = arr[0];

    // Find the maximum and minimum elements in the array
    for (i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
        if (arr[i] < min)
        {
            min = arr[i];
        }
    }

    // Create an array of buckets
    int numBuckets = max - min + 1;
    int **buckets = (int **)malloc(sizeof(int *) * numBuckets);
    for (i = 0; i < numBuckets; i++)
    {
        buckets[i] = (int *)malloc(sizeof(int) * n);
    }

    // Initialize the buckets
    for (i = 0; i < numBuckets; i++)
    {
        for (j = 0; j < n; j++)
        {
            buckets[i][j] = 0;
        }
    }

    // Distribute the elements into the buckets
    for (i = 0; i < n; i++)
    {
        int bucketIndex = arr[i] - min;
        buckets[bucketIndex][i] = arr[i];
    }

    // Sort the elements in each bucket
    for (i = 0; i < numBuckets; i++)
    {
        insertionSort(buckets[i], n);
    }

    // Concatenate the buckets into the original array
    int index = 0;
    for (i = 0; i < numBuckets; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (buckets[i][j] != 0)
            {
                arr[index++] = buckets[i][j];
            }
        }
    }

    // Free the memory allocated for the buckets
    for (i = 0; i < numBuckets; i++)
    {
        free(buckets[i]);
    }
    free(buckets);
}

void insertionSort(int *arr, int n)
{
    int i, j, key;
    for (i = 1; i < n; i++)
    {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main()
{
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucketSort(arr, n);

    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}