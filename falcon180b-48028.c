//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int main()
{
    int arr[SIZE];
    int i, j, sum = 0;

    srand(time(NULL));

    // Fill array with random integers
    for (i = 0; i < SIZE; i++)
    {
        arr[i] = rand() % 100;
    }

    // Print original array
    printf("Original array:\n");
    for (i = 0; i < SIZE; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort array in ascending order
    for (i = 0; i < SIZE - 1; i++)
    {
        for (j = 0; j < SIZE - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Print sorted array
    printf("Sorted array in ascending order:\n");
    for (i = 0; i < SIZE; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate sum of array elements
    for (i = 0; i < SIZE; i++)
    {
        sum += arr[i];
    }

    // Print sum of array elements
    printf("Sum of array elements: %d\n", sum);

    return 0;
}