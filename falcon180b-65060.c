//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>

#define MAX 100

void insert(int arr[], int n, int x)
{
    int i = n - 1;
    while (i >= 0 && arr[i] > x)
    {
        arr[i + 1] = arr[i];
        i--;
    }
    arr[i + 1] = x;
}

void bucketSort(int arr[], int n)
{
    int max = arr[0];
    int min = arr[0];
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > max)
            max = arr[i];
        if (arr[i] < min)
            min = arr[i];
    }

    int range = max - min + 1;
    int *bucket = (int *)malloc(range * sizeof(int));
    memset(bucket, 0, range * sizeof(int));

    for (int i = 0; i < n; i++)
    {
        int index = (arr[i] - min) / (MAX / range);
        insert(bucket + index * range, n, arr[i]);
    }

    int j = 0;
    for (int i = 0; i < range; i++)
    {
        while (bucket[i]!= -1)
        {
            arr[j++] = bucket[i];
            i = (i + 1) % range;
        }
    }

    free(bucket);
}

int main()
{
    int arr[] = { 23, 45, 12, 67, 34, 89, 56, 78, 32, 98 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    bucketSort(arr, n);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    return 0;
}