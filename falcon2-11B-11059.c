//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: ultraprecise
#include<stdio.h>
#include<stdlib.h>

void bucketSort(int arr[], int n)
{
    int i, j, k, max, min;
    int *buckets[100], buckets_count[100];
    int *temp = (int *)malloc(n * sizeof(int));
    int temp_count;

    for (i = 0; i < 100; i++)
        buckets_count[i] = 0;

    // Find the maximum and minimum elements in the array
    max = arr[0];
    min = arr[0];
    for (i = 1; i < n; i++)
    {
        if (arr[i] > max)
            max = arr[i];
        else if (arr[i] < min)
            min = arr[i];
    }

    // Sort the array into buckets based on the maximum and minimum values
    for (i = 0; i < n; i++)
    {
        if (arr[i] >= max)
        {
            if (buckets_count[arr[i] - max] == 100)
            {
                buckets_count[arr[i] - max] = 0;
                buckets[arr[i] - max] = (int *)malloc(sizeof(int));
            }
            buckets[arr[i] - max][buckets_count[arr[i] - max]] = arr[i];
            buckets_count[arr[i] - max]++;
        }
        else if (arr[i] < min)
        {
            if (buckets_count[arr[i] - min] == 100)
            {
                buckets_count[arr[i] - min] = 0;
                buckets[arr[i] - min] = (int *)malloc(sizeof(int));
            }
            buckets[arr[i] - min][buckets_count[arr[i] - min]] = arr[i];
            buckets_count[arr[i] - min]++;
        }
    }

    // Recursively sort each bucket
    for (i = 0; i < 100; i++)
    {
        if (buckets_count[i] > 0)
        {
            temp_count = 0;
            for (j = 0; j < buckets_count[i]; j++)
            {
                temp[temp_count] = buckets[i][j];
                temp_count++;
            }
            temp_count = 0;
            bucketSort(temp, temp_count);
            for (j = 0; j < temp_count; j++)
                buckets[i][j] = temp[j];
        }
    }

    // Copy the sorted array back to the original array
    for (i = 0; i < n; i++)
        arr[i] = buckets[i][0];

    // Free allocated memory
    for (i = 0; i < 100; i++)
        if (buckets[i])
            free(buckets[i]);
}

int main()
{
    int arr[] = {10, 5, 8, 2, 9, 1, 6, 7, 3, 4};
    int n = sizeof(arr) / sizeof(arr[0]);
    bucketSort(arr, n);
    printf("Sorted array: \n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    return 0;
}