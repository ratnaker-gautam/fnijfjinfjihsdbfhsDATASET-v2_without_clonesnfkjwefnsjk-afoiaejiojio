//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    clock_t start, end;
    double duration;

    // Allocate memory for an array of 10,000 integers
    int *arr = (int *)malloc(10000 * sizeof(int));

    // Initialize the array with random numbers
    for (int i = 0; i < 10000; i++)
    {
        arr[i] = rand() % 1000;
    }

    // Start the timer
    start = clock();

    // Bubble sort the array in ascending order
    bubbleSort(arr, 10000);

    // End the timer
    end = clock();

    // Calculate the duration
    duration = (double)(end - start) / CLOCKS_PER_SEC;

    // Print the duration
    printf("The duration of the sorting process is: %.2f seconds\n", duration);

    // Free the memory
    free(arr);

    return 0;
}

void bubbleSort(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (arr[i] > arr[j])
            {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}