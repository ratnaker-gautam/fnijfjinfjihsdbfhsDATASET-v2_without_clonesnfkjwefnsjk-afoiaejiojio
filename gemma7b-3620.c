//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000

void mergeSort(int arr[], int n)
{
    if (n <= 1)
    {
        return;
    }

    int mid = n / 2;
    int leftArr[mid];
    int rightArr[n - mid];

    for (int i = 0; i < mid; i++)
    {
        leftArr[i] = arr[i];
    }

    for (int i = mid; i < n; i++)
    {
        rightArr[i - mid] = arr[i];
    }

    mergeSort(leftArr, mid);
    mergeSort(rightArr, n - mid);

    int i = 0, j = 0, k = 0;
    while (i < mid && j < n - mid)
    {
        if (leftArr[i] < rightArr[j])
        {
            arr[k] = leftArr[i];
            i++;
        }
        else
        {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }

    while (i < mid)
    {
        arr[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < n - mid)
    {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}

int main()
{
    int arr[] = {4, 3, 8, 6, 2, 5, 9, 1, 7, 3};
    int n = sizeof(arr) / sizeof(int);

    mergeSort(arr, n);

    printf("Sorted array:");
    for (int i = 0; i < n; i++)
    {
        printf(" %d", arr[i]);
    }

    printf("\n");

    return 0;
}