//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    // Define an array of 10 million integers
    int *arr = (int *)malloc(10000000 * sizeof(int));

    // Fill the array with random numbers
    for (int i = 0; i < 10000000; i++)
    {
        arr[i] = rand() % 1000000;
    }

    // Benchmark the sorting algorithm
    clock_t start = clock();
    quickSort(arr, 0, 9999999);
    clock_t end = clock();

    // Calculate the time taken for sorting
    double timeTaken = (double)(end - start) / CLOCKS_PER_SEC;

    // Print the time taken
    printf("Time taken for sorting: %.2f seconds\n", timeTaken);

    // Free the memory allocated for the array
    free(arr);
}

void quickSort(int *arr, int low, int high)
{
    if (low < high)
    {
        int partitionIndex = partition(arr, low, high);

        quickSort(arr, low, partitionIndex - 1);
        quickSort(arr, partitionIndex + 1, high);
    }
}

int partition(int *arr, int low, int high)
{
    int pivotElement = arr[high];
    int i = (low - 1);

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivotElement)
        {
            i++;

            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int partitionIndex = i + 1;

    return partitionIndex;
}