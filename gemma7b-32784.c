//Gemma-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

void bucketSort(int *arr, int n)
{
    int i, j, k, bucketSize, *bucket, **arrBucket;

    bucketSize = n / 10 + 1;
    bucket = (int *)malloc(bucketSize * sizeof(int));
    arrBucket = (int **)malloc(n * sizeof(int *));

    for (i = 0; i < n; i++)
    {
        arrBucket[i] = &bucket[0];
    }

    for (i = 0; i < n; i++)
    {
        k = arr[i] / bucketSize;
        arrBucket[i] = bucket[k];
        bucket[k]++;
    }

    for (i = 0; i < bucketSize; i++)
    {
        for (j = 0; bucket[j] > 0; j++)
        {
            arr[j] = bucket[j] * bucketSize + i;
            bucket[j]--;
        }
    }

    free(bucket);
    free(arrBucket);
}

int main()
{
    int n, i, arr[100], *arrSorted;

    n = 100;
    arrSorted = (int *)malloc(n * sizeof(int));

    for (i = 0; i < n; i++)
    {
        arr[i] = rand() % 1000;
    }

    bucketSort(arr, n);

    for (i = 0; i < n; i++)
    {
        arrSorted[i] = arr[i];
    }

    for (i = 0; i < n; i++)
    {
        printf("%d ", arrSorted[i]);
    }

    printf("\n");

    free(arrSorted);

    return 0;
}