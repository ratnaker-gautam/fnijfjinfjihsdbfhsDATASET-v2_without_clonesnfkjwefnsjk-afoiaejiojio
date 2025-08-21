//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void merge_sort(int arr[], int n)
{
    if (n <= 1)
        return;

    int mid = n / 2;
    int left_arr[mid];
    int right_arr[n - mid];

    for (int i = 0; i < mid; i++)
        left_arr[i] = arr[i];

    for (int i = mid; i < n; i++)
        right_arr[i - mid] = arr[i];

    merge_sort(left_arr, mid);
    merge_sort(right_arr, n - mid);

    int i = 0, j = 0, k = 0;
    while (i < mid && j < n - mid)
    {
        if (left_arr[i] <= right_arr[j])
            arr[k++] = left_arr[i++];
        else
            arr[k++] = right_arr[j++];
    }

    while (i < mid)
        arr[k++] = left_arr[i++];

    while (j < n - mid)
        arr[k++] = right_arr[j++];

    return;
}

int main()
{
    int arr[] = {4, 3, 8, 6, 2, 5, 1, 9, 7, 3};
    int n = sizeof(arr) / sizeof(int);

    merge_sort(arr, n);

    printf("Sorted array:");
    for (int i = 0; i < n; i++)
        printf(" %d", arr[i]);

    printf("\n");

    return 0;
}