//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

void heapSort(int arr[], int n);

int main()
{
    int n = MAX_SIZE;
    int arr[n];

    // Populate the array with random numbers
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand() % 1000;
    }

    // Sort the array in descending order
    heapSort(arr, n);

    // Print the sorted array
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}

void heapSort(int arr[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && arr[left] > arr[i])
        {
            int temp = arr[left];
            arr[left] = arr[i];
            arr[i] = temp;
        }

        if (right < n && arr[right] > arr[i])
        {
            int temp = arr[right];
            arr[right] = arr[i];
            arr[i] = temp;
        }
    }

    int i = 0;
    int temp = arr[0];
    arr[0] = arr[n - 1];
    arr[n - 1] = temp;

    n--;

    heapSort(arr, n);
}