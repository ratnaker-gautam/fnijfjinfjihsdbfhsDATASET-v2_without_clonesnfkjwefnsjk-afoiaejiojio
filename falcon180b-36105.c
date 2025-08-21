//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000

int main()
{
    int i, j, k, n, sum = 0;
    double start_time, end_time;
    int arr[MAX_SIZE];

    srand(time(NULL));

    // Fill the array with random numbers
    for (i = 0; i < MAX_SIZE; i++)
    {
        arr[i] = rand() % 100;
    }

    // Sort the array using merge sort
    start_time = clock();
    for (n = 1; n < MAX_SIZE; n *= 2)
    {
        for (i = 0; i < MAX_SIZE - n; i += 2*n)
        {
            j = i;
            k = i + n - 1;
            if (k >= MAX_SIZE - 1)
            {
                k = MAX_SIZE - 1;
            }

            while (j <= k)
            {
                if (arr[j] > arr[k])
                {
                    int temp = arr[j];
                    arr[j] = arr[k];
                    arr[k] = temp;
                    j++;
                    k--;
                }
                else
                {
                    j++;
                }
            }
        }
    }
    end_time = clock();

    // Calculate the sum of the sorted array
    for (i = 0; i < MAX_SIZE; i++)
    {
        sum += arr[i];
    }

    // Print the result
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\nSum of the array: %d\n", sum);

    // Print the execution time
    printf("Execution time: %.6f seconds\n", (double) (end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}