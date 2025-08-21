//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Function to perform bucket sort
void bucketSort(int arr[], int n)
{
    int i, j, k, m;
    int *bucket[10];

    // Create buckets
    for (i = 0; i < 10; i++)
        bucket[i] = (int*)malloc(sizeof(int)*10);

    // Fill buckets
    for (i = 0; i < n; i++)
        bucket[(arr[i] % 10)][arr[i] / 10]++;

    // Sort buckets
    for (i = 1; i < 10; i++)
        for (j = 0; j < 10; j++)
            bucket[j][i] += bucket[j][i - 1];

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < 10; j++)
            bucket[j][bucket[j][i % 10] - 1]--;

        for (k = 9; k >= 0; k--)
            for (m = 0; m < bucket[k][0]; m++)
                arr[i + m] = k;
    }
}

int main()
{
    int arr[] = {8, 4, 5, 2, 6, 1, 3, 9, 7, 0};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    bucketSort(arr, n);

    printf("\nSorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    return 0;
}