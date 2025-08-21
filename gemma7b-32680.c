//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000

void quicksort(int arr[], int low, int high)
{
    int i, j, pivot, partition;

    if (low < high)
    {
        pivot = arr[high];
        partition = low;

        for (i = low; i < high; i++)
        {
            if (arr[i] < pivot)
            {
                swap(arr, i, partition);
                partition++;
            }
        }

        quicksort(arr, low, partition - 1);
        quicksort(arr, partition, high);
    }
}

void swap(int arr[], int i, int j)
{
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

int main()
{
    int n, i, arr[MAX], time_taken;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements: ");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    clock_t start, end;
    start = clock();
    quicksort(arr, 0, n - 1);
    end = clock();

    time_taken = (end - start) / CLOCKS_PER_SEC;

    printf("The sorted array is: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\nTime taken: %d milliseconds", time_taken);

    return 0;
}