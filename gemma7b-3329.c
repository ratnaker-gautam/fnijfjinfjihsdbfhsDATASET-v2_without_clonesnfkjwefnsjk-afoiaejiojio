//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void quicksort(int arr[], int n)
{
    quicksort(arr, n - 1);
    partition(arr, n);
}

void partition(int arr[], int n)
{
    int i = 0, j = n - 1, pivot = arr[n - 1];
    while (i < j)
    {
        if (arr[i] > pivot)
        {
            swap(&arr[i], &arr[j]);
            j--;
        }
        else
            i++;
    }
    quicksort(arr, n - 1);
}

int main()
{
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(int);

    quicksort(arr, n);

    printf("Sorted array:");
    for (int i = 0; i < n; i++)
    {
        printf(" %d", arr[i]);
    }

    printf("\n");

    return 0;
}