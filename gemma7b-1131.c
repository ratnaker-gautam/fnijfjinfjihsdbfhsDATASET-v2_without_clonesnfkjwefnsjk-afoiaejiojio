//Gemma-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void bucket_sort(int arr[], int n)
{
    int i, j, k, count[MAX], bucket[MAX], temp[n];

    for (i = 0; i < MAX; i++)
    {
        count[i] = 0;
        bucket[i] = NULL;
    }

    for (i = 0; i < n; i++)
    {
        count[arr[i]]++;
    }

    for (i = 1; i < MAX; i++)
    {
        count[i] += count[i - 1];
    }

    for (i = n - 1; i >= 0; i--)
    {
        bucket[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }

    for (i = 0; i < n; i++)
    {
        temp[i] = bucket[i];
    }

    for (i = 0; i < n; i++)
    {
        arr[i] = temp[i];
    }
}

int main()
{
    int arr[] = {4, 3, 5, 2, 8, 6, 1, 9, 7, 3};
    int n = sizeof(arr) / sizeof(int);

    bucket_sort(arr, n);

    printf("Sorted array:");
    for (int i = 0; i < n; i++)
    {
        printf(" %d", arr[i]);
    }

    printf("\n");

    return 0;
}