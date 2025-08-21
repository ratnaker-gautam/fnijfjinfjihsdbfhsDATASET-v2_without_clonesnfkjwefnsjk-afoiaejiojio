//Gemma-7B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

// Define an array of integers
int arr[] = {4, 2, 8, 6, 1, 9, 3, 7, 5, 0};

// Sort the array in ascending order using the QuickSort algorithm

void quickSort(int arr[], int low, int high)
{
    int partitionIndex = partition(arr, low, high);

    if (low < partitionIndex - 1)
    {
        quickSort(arr, low, partitionIndex - 1);
    }

    if (high > partitionIndex)
    {
        quickSort(arr, partitionIndex + 1, high);
    }
}

// Partition the array around the pivot element

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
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

    return (i + 1);
}

int main()
{
    quickSort(arr, 0, 9);

    printf("Sorted array:");
    for (int i = 0; i < 10; i++)
    {
        printf(" %d ", arr[i]);
    }

    printf("\n");

    return 0;
}