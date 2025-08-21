//Gemma-7B DATASET v1.0 Category: Sorting ; Style: genius
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n = 0;
    scanf("Enter the number of elements: ", &n);

    int arr[n];
    printf("Enter the elements: ");
    for (int i = 0; i < n; i++)
    {
        scanf("%d ", &arr[i]);
    }

    quickSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}

void quickSort(int arr[], int n)
{
    partition(arr, n, 0);
}

void partition(int arr[], int n, int low)
{
    int high = n - 1;
    int pivot = arr[low];

    while (low < high)
    {
        int i = low + 1;
        int j = high;

        while (i <= j)
        {
            if (arr[i] <= pivot)
            {
                swap(arr, i, j);
                j--;
            }
            i++;
        }

        arr[low] = arr[j];
        arr[j] = pivot;
        low++;
    }
}

void swap(int arr[], int i, int j)
{
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}