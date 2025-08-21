//Gemma-7B DATASET v1.0 Category: Sorting ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{
    int n = 0;
    scanf("Enter the number of elements: ", &n);

    char **arr = (char **)malloc(n * sizeof(char *));

    for (int i = 0; i < n; i++)
    {
        arr[i] = (char *)malloc(20 * sizeof(char));
    }

    for (int i = 0; i < n; i++)
    {
        printf("Enter the element: ");
        scanf("%s", arr[i]);
    }

    int **cmp = (int **)malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++)
    {
        cmp[i] = (int *)malloc(20 * sizeof(int));
    }

    for (int i = 0; i < n; i++)
    {
        cmp[i] = strcmp(arr[i], arr[0]);
    }

    quickSort(arr, cmp, n);

    printf("Sorted array: ");

    for (int i = 0; i < n; i++)
    {
        printf("%s ", arr[i]);
    }

    printf("\n");

    for (int i = 0; i < n; i++)
    {
        free(arr[i]);
    }

    free(arr);

    return 0;
}

void quickSort(char **arr, int **cmp, int n)
{
    quickSortRecursively(arr, cmp, 0, n - 1);
}

void quickSortRecursively(char **arr, int **cmp, int low, int high)
{
    if (low < high)
    {
        int partitionIndex = partition(arr, cmp, low, high);

        quickSortRecursively(arr, cmp, low, partitionIndex - 1);
        quickSortRecursively(arr, cmp, partitionIndex + 1, high);
    }
}

int partition(char **arr, int **cmp, int low, int high)
{
    char *pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j < high; j++)
    {
        if (cmp[j] < cmp[high])
        {
            i++;

            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);

    return (i + 1);
}