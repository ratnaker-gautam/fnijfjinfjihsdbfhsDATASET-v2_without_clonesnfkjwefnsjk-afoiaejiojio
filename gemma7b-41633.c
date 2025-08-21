//Gemma-7B DATASET v1.0 Category: Sorting ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n = 5;
    int arr[] = {3, 5, 8, 2, 4};

    // Sort the array in ascending order
    quickSort(arr, n);

    // Print the sorted array
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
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
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}