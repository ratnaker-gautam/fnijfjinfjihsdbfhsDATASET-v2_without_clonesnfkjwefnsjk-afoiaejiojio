//Gemma-7B DATASET v1.0 Category: Sorting ; Style: active
#include <stdio.h>
#include <stdlib.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{
    int n = 5;
    int arr[] = {4, 3, 8, 6, 2};

    printf("Original array:");
    for (int i = 0; i < n; i++)
    {
        printf(" %d ", arr[i]);
    }

    quickSort(arr, n);

    printf("\nSorted array:");
    for (int i = 0; i < n; i++)
    {
        printf(" %d ", arr[i]);
    }

    return 0;
}

void quickSort(int arr[], int n)
{
    quicksort(arr, 0, n - 1);
}

void quicksort(int arr[], int low, int high)
{
    if (low < high)
    {
        int partitionIndex = partition(arr, low, high);

        quicksort(arr, low, partitionIndex - 1);
        quicksort(arr, partitionIndex + 1, high);
    }
}

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);

    return i + 1;
}