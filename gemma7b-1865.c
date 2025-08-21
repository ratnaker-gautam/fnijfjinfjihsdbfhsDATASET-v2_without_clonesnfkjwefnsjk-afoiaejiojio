//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

void quicksort(int arr[], int n)
{
    int i, j, partition_index;
    if (n <= 1)
        return;
    partition_index = partition(arr, n, 0);
    quicksort(arr, partition_index);
    quicksort(arr + partition_index, n - partition_index);
}

int partition(int arr[], int n, int low)
{
    int high, pivot, i, j;
    pivot = arr[low];
    high = low + 1;
    i = low;
    for (j = high; j < n; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i];
    arr[i] = arr[low];
    arr[low] = temp;
    return i;
}

int main()
{
    int arr[MAX_SIZE] = {4, 3, 8, 6, 2, 5, 9, 1, 7, 3};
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