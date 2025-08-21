//Gemma-7B DATASET v1.0 Category: Sorting ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char arr[] = {'a', 'c', 'e', 'g', 'i', 'k', 'm', 'o', 'q', 's', 'u', 'w', 'y', 'z'};
    int n = sizeof(arr) / sizeof(char);

    printf("Original array:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%c ", arr[i]);
    }

    quickSort(arr, n);

    printf("\nSorted array:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%c ", arr[i]);
    }

    return 0;
}

void quickSort(char *arr, int n)
{
    quickSortHelper(arr, 0, n - 1);
}

void quickSortHelper(char *arr, int low, int high)
{
    if (low < high)
    {
        int partitionIndex = partition(arr, low, high);

        quickSortHelper(arr, low, partitionIndex - 1);
        quickSortHelper(arr, partitionIndex + 1, high);
    }
}

int partition(char *arr, int low, int high)
{
    char pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            char temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    char temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return (i + 1);
}