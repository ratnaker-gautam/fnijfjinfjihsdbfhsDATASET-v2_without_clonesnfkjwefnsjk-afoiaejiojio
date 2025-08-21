//Gemma-7B DATASET v1.0 Category: Sorting ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{
    int arr[MAX] = {5, 3, 8, 2, 4, 7, 1, 9, 6, 0};
    int n = MAX;

    // Sorting the array in descending order using the QuickSort algorithm
    quickSort(arr, n);

    printf("Sorted array:");
    for (int i = 0; i < n; i++)
    {
        printf(" %d", arr[i]);
    }

    printf("\n");

    return 0;
}

void quickSort(int *arr, int n)
{
    quickSortRecursive(arr, 0, n - 1);
}

void quickSortRecursive(int *arr, int low, int high)
{
    if (low < high)
    {
        int partitionIndex = partition(arr, low, high);

        quickSortRecursive(arr, low, partitionIndex - 1);
        quickSortRecursive(arr, partitionIndex + 1, high);
    }
}

int partition(int *arr, int low, int high)
{
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;

            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);

    return (i + 1);
}