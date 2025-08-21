//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
    // Variables for performance profiling
    double start_time = 0.0;
    double end_time = 0.0;
    double total_time = 0.0;

    // Allocate memory for an array of 10 million integers
    int *arr = (int *)malloc(10000000 * sizeof(int));

    // Initialize the array with random numbers
    for (int i = 0; i < 10000000; i++)
    {
        arr[i] = rand() % 1000;
    }

    // Start the timer
    start_time = clock() / CLOCKS_PER_SEC;

    // Perform a bubble sort on the array
    bubble_sort(arr, 10000000);

    // Stop the timer
    end_time = clock() / CLOCKS_PER_SEC;

    // Calculate the total time taken
    total_time = end_time - start_time;

    // Print the total time taken
    printf("The total time taken to sort the array is: %.2lf seconds\n", total_time);

    // Free the memory allocated for the array
    free(arr);

    return 0;
}

void bubble_sort(int *arr, int n)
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