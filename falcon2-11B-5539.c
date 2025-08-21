//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bucketSort(int arr[], int n)
{
    int i, j, k, l;
    int *bucket[10];
    int *temp = (int *)malloc(n * sizeof(int));

    for (i = 0; i < n; i++)
    {
        bucket[arr[i] % 10] = (int *)realloc(bucket[arr[i] % 10], (arr[i] % 10 + 1) * sizeof(int));
        bucket[arr[i] % 10][arr[i] % 10] = arr[i];
    }

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < (arr[i] % 10); j++)
        {
            printf("%d ", bucket[i][j]);
        }
        printf("\n");
    }

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < (arr[i] % 10); j++)
        {
            arr[j] = bucket[i][j];
        }
    }

    free(temp);
}

int main()
{
    int arr[] = {10, 5, 7, 8, 9, 1, 3, 6, 2, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("After sorting:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}