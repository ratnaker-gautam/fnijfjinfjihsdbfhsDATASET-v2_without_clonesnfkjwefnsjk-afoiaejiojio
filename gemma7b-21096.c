//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

void quicksort(int arr[], int n);

int main()
{
    int arr[] = {4, 2, 8, 7, 6, 3, 1, 9, 5, 0};
    int n = sizeof(arr) / sizeof(int);

    quicksort(arr, n);

    printf("Sorted array:");
    for (int i = 0; i < n; i++)
    {
        printf(" %d", arr[i]);
    }

    return 0;
}

void quicksort(int arr[], int n)
{
    if (n <= 1)
    {
        return;
    }

    int pivot = arr[0];
    int i = 1;
    int j = n - 1;

    while (i <= j)
    {
        if (arr[i] < pivot)
        {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            j--;
        }
        else
        {
            i++;
        }
    }

    quicksort(arr, n - 1);
    quicksort(arr + n - 1, n - 1);
}