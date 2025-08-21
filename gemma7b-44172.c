//Gemma-7B DATASET v1.0 Category: Sorting ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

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

    merge(arr, leftArr, rightArr, n);
}

void merge(int arr[], int leftSize, int rightSize, int n)
{
    int i = 0, j = 0, k = 0;

    while (i < leftSize && j < rightSize)
    {
        if (arr[i] < arr[j])
        {
            arr[k] = arr[i];
            i++;
        }
        else
        {
            arr[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i < leftSize)
    {
        arr[k] = arr[i];
        i++;
        k++;
    }

    while (j < rightSize)
    {
        arr[k] = arr[j];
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