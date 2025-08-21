//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: lively
#include <stdio.h>

// Bucket Sort
void bucketSort(int arr[], int n)
{
    int i, j, k;
    int max_val = arr[n-1];

    // Creating array of buckets
    int bucket[max_val+1];

    // Initializing all the elements of the bucket array to 0
    for (i = 0; i < max_val+1; i++)
        bucket[i] = 0;

    // Counting the number of elements in each bucket
    for (i = 0; i < n; i++)
        bucket[arr[i]]++;

    // Counting the number of elements in each bucket
    for (i = 1; i < max_val+1; i++)
        bucket[i] += bucket[i-1];

    // Moving the elements to their respective buckets
    for (i = 0; i < n; i++)
    {
        k = arr[i];
        for (j = k; j <= max_val; j++)
            bucket[j]--;
        arr[i] = k;
    }

    // Moving the elements from the buckets back to the original array
    for (i = 0; i < n; i++)
    {
        k = arr[i];
        for (j = k; j > 0; j--)
            arr[bucket[j]] = arr[i];
    }
}

// Driver code
int main()
{
    int arr[] = {64, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("Given array is: \n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    bucketSort(arr, n);

    printf("Sorted array is: \n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}