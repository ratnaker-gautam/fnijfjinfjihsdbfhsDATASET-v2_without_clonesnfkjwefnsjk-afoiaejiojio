//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void quicksort(int arr[], int n)
{
    quicksort_recur(arr, 0, n - 1);
}

void quicksort_recur(int arr[], int low, int high)
{
    if (low < high)
    {
        int partition_index = partition(arr, low, high);
        quicksort_recur(arr, low, partition_index - 1);
        quicksort_recur(arr, partition_index + 1, high);
    }
}

int partition(int arr[], int low, int high)
{
    int pivot_element = arr[high];
    int i = (low - 1);

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot_element)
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
    int n = 10;
    int arr[n];

    // Generating random numbers
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand() % 100;
    }

    clock_t start = clock();
    quicksort(arr, n);
    clock_t end = clock();

    // Printing the sorted array
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    // Calculating the time taken
    int time_taken = (end - start) * 1000 / CLOCKS_PER_SEC;

    // Displaying the time taken
    printf("\nTime taken: %d ms", time_taken);

    return 0;
}