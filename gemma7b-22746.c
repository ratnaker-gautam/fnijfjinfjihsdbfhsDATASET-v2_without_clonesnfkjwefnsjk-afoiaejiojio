//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000

int main()
{
    // Allocate memory for an array of integers
    int *arr = (int *)malloc(MAX_NUM * sizeof(int));

    // Initialize the array with random numbers
    for (int i = 0; i < MAX_NUM; i++)
    {
        arr[i] = rand() % MAX_NUM;
    }

    // Sort the array in descending order using quicksort
    quickSort(arr, MAX_NUM);

    // Print the sorted array
    for (int i = 0; i < MAX_NUM; i++)
    {
        printf("%d ", arr[i]);
    }

    // Free the memory allocated for the array
    free(arr);

    return 0;
}

void quickSort(int *arr, int n)
{
    quickSortHelper(arr, 0, n - 1);
}

void quickSortHelper(int *arr, int low, int high)
{
    if (low < high)
    {
        int partitionIndex = partition(arr, low, high);

        quickSortHelper(arr, low, partitionIndex - 1);
        quickSortHelper(arr, partitionIndex + 1, high);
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