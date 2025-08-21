//Gemma-7B DATASET v1.0 Category: Sorting ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Macro to swap two pointers
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to sort an array in ascending order using Merge Sort
void mergeSort(int *arr, int n)
{
    if (n <= 1)
    {
        return;
    }

    int mid = n / 2;
    int leftArray[mid];
    int rightArray[n - mid];

    for (int i = 0; i < mid; i++)
    {
        leftArray[i] = arr[i];
    }

    for (int i = mid; i < n; i++)
    {
        rightArray[i - mid] = arr[i];
    }

    mergeSort(leftArray, mid);
    mergeSort(rightArray, n - mid);

    merge(leftArray, rightArray, arr, n);
}

// Function to merge two sorted arrays
void merge(int *a, int *b, int *c, int n)
{
    int i = 0, j = 0, k = 0;

    while (i < n && j < n)
    {
        if (a[i] < b[j])
        {
            c[k] = a[i];
            i++;
        }
        else
        {
            c[k] = b[j];
            j++;
        }
        k++;
    }

    // Copy remaining elements of a, if any
    while (i < n)
    {
        c[k] = a[i];
        i++;
        k++;
    }

    // Copy remaining elements of b, if any
    while (j < n)
    {
        c[k] = b[j];
        j++;
        k++;
    }
}

int main()
{
    int arr[] = {4, 3, 8, 6, 2, 5, 9, 1, 7, 3};
    int n = sizeof(arr) / sizeof(int);

    mergeSort(arr, n);

    printf("Sorted array:");
    for (int i = 0; i < n; i++)
    {
        printf(" %d ", arr[i]);
    }

    printf("\n");

    return 0;
}