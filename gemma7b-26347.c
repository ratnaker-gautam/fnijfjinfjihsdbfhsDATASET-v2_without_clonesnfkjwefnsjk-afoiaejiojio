//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

void merge_sort(int arr[], int n);
void quick_sort(int arr[], int low, int high);

int main()
{
    int arr[MAX_SIZE] = {4, 3, 8, 6, 2, 5, 9, 1, 7, 3};
    int n = sizeof(arr) / sizeof(int);

    printf("Original array:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    merge_sort(arr, n);
    quick_sort(arr, 0, n - 1);

    printf("\nSorted array using merge sort:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\nSorted array using quick sort:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}

void merge_sort(int arr[], int n)
{
    if (n <= 1)
    {
        return;
    }

    int mid = n / 2;
    int left_half[mid];
    int right_half[n - mid];

    for (int i = 0; i < mid; i++)
    {
        left_half[i] = arr[i];
    }

    for (int i = mid; i < n; i++)
    {
        right_half[i - mid] = arr[i];
    }

    merge_sort(left_half, mid);
    merge_sort(right_half, n - mid);

    int i = 0, j = 0, k = 0;
    while (i < mid && j < n - mid)
    {
        if (left_half[i] < right_half[j])
        {
            arr[k] = left_half[i];
            i++;
        }
        else
        {
            arr[k] = right_half[j];
            j++;
        }
        k++;
    }

    while (i < mid)
    {
        arr[k] = left_half[i];
        i++;
        k++;
    }

    while (j < n - mid)
    {
        arr[k] = right_half[j];
        j++;
        k++;
    }
}

void quick_sort(int arr[], int low, int high)
{
    if (low < high)
    {
        int partition_index = partition(arr, low, high);

        quick_sort(arr, low, partition_index - 1);
        quick_sort(arr, partition_index + 1, high);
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