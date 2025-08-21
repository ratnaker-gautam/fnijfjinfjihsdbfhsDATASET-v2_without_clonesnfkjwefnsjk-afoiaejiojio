//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Function to perform Bucket Sort
void bucketSort(int arr[], int n)
{
    int i, j, k, count, max_ele;
    int* buckets[100];

    // Allocating memory for buckets
    for (i = 0; i < 100; i++)
        buckets[i] = (int*)malloc(sizeof(int));

    // Counting number of elements in each bucket
    for (i = 0; i < n; i++)
    {
        count = 0;
        for (j = 0; j < 100; j++)
        {
            if (arr[i] <= (j + 1) * max_ele)
            {
                buckets[j][count] = arr[i];
                count++;
            }
        }
    }

    // Reversing order of elements in each bucket
    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < count; j++)
            printf("%d ", buckets[i][j]);
        printf("\n");
    }

    // Copying elements back to original array
    for (i = 0; i < n; i++)
    {
        k = 0;
        for (j = 0; j < 100; j++)
        {
            if (k < count && buckets[j][k] == arr[i])
            {
                arr[i] = buckets[j][k];
                k++;
            }
        }
    }

    // Freeing memory
    for (i = 0; i < 100; i++)
        free(buckets[i]);
}

int main()
{
    int arr[] = {5, 2, 4, 1, 7, 6, 3, 8};
    int n = sizeof(arr) / sizeof(arr[0]);
    bucketSort(arr, n);
    return 0;
}